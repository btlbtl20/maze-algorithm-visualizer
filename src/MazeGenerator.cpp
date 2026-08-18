#include "MazeGenerator.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <vector>

#include "UnionFind.h"

using Clock = std::chrono::steady_clock;

namespace {
std::mt19937& rng() {
    static std::mt19937 engine(std::random_device{}());
    return engine;
}

// 迷宫通道只在“行列都是奇数”的格子上生成，
// 这样相邻通道之间一定隔着墙，迷宫结构更规整。
bool isOddCell(int r, int c) {
    return r % 2 == 1 && c % 2 == 1;
}

std::vector<std::pair<int, int>> collectOddCells(const MazeMap& map) {
    std::vector<std::pair<int, int>> cells;
    for (int r = 1; r < map.rows(); r += 2) {
        for (int c = 1; c < map.cols(); c += 2) {
            cells.emplace_back(r, c);
        }
    }
    return cells;
}
} // namespace

GenerationResult MazeGenerator::generate(MazeMap& map,
                                         GenerationAlgorithm algorithm) {
    // 每次生成前先清空旧动画帧。
    steps_.clear();
    const auto begin = Clock::now();

    // 根据选择的算法调用对应的生成函数。
    switch (algorithm) {
        case GenerationAlgorithm::DFS:
            generateDFS(map);
            break;
        case GenerationAlgorithm::Prim:
            generatePrim(map);
            break;
        case GenerationAlgorithm::Kruskal:
            generateKruskal(map);
            break;
    }

    const auto end = Clock::now();
    // 统计生成了多少帧、花了多少时间。
    GenerationResult result;
    result.totalSteps = static_cast<int>(steps_.size());
    result.elapsedMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();
    return result;
}

const std::vector<std::pair<int, int>>& MazeGenerator::animationSteps() const {
    // 返回动画帧序列，供主程序播放。
    return steps_;
}

void MazeGenerator::record(int row, int col) {
    // 每个算法在改变一个格子后调用一次，把坐标保存下来。
    steps_.push_back(std::make_pair(row, col));
}

void MazeGenerator::generateDFS(MazeMap& map) {
    // DFS 回溯：用栈保存当前路径，能走就随机走，走不了就回溯。
    map.fill(CellType::Wall);

    std::vector<std::pair<int, int>> oddCells = collectOddCells(map);
    if (oddCells.empty()) {
        map.setCell(0, 0, CellType::Empty);
        record(0, 0);
        return;
    }

    std::uniform_int_distribution<int> pickStart(0,
                                                 static_cast<int>(oddCells.size()) - 1);
    std::pair<int, int> start = oddCells[pickStart(rng())];
    map.setCell(start.first, start.second, CellType::Empty);
    record(start.first, start.second);

    std::vector<std::pair<int, int>> stack;
    stack.push_back(start);

    const int dr[4] = {-2, 2, 0, 0};
    const int dc[4] = {0, 0, -2, 2};

    while (!stack.empty()) {
        std::pair<int, int> cur = stack.back();

        std::vector<int> order = {0, 1, 2, 3};
        std::shuffle(order.begin(), order.end(), rng());

        bool moved = false;
        for (int k : order) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];
            int wr = cur.first + dr[k] / 2;
            int wc = cur.second + dc[k] / 2;

            if (map.inBounds(nr, nc) && map.inBounds(wr, wc) &&
                isOddCell(nr, nc) &&
                map.cell(nr, nc) == CellType::Wall &&
                map.cell(wr, wc) == CellType::Wall) {
                map.setCell(wr, wc, CellType::Empty);
                record(wr, wc);
                map.setCell(nr, nc, CellType::Empty);
                record(nr, nc);
                stack.push_back(std::make_pair(nr, nc));
                moved = true;
                break;
            }
        }

        if (!moved) {
            stack.pop_back();
        }
    }
}

void MazeGenerator::generatePrim(MazeMap& map) {
    // Prim：随机起点开始，不断从“边界墙”里随机选一堵打通。
    map.fill(CellType::Wall);

    std::vector<std::pair<int, int>> oddCells = collectOddCells(map);
    if (oddCells.empty()) {
        map.setCell(0, 0, CellType::Empty);
        record(0, 0);
        return;
    }

    std::uniform_int_distribution<int> pickStart(0,
                                                 static_cast<int>(oddCells.size()) - 1);
    std::pair<int, int> start = oddCells[pickStart(rng())];
    map.setCell(start.first, start.second, CellType::Empty);
    record(start.first, start.second);

    std::vector<std::vector<bool>> inFrontier(
        map.rows(), std::vector<bool>(map.cols(), false));
    std::vector<std::pair<int, int>> frontier;

    const int dr[4] = {-2, 2, 0, 0};
    const int dc[4] = {0, 0, -2, 2};

    auto addFrontier = [&](int r, int c) {
        for (int k = 0; k < 4; ++k) {
            int wr = r + dr[k] / 2;
            int wc = c + dc[k] / 2;
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (map.inBounds(wr, wc) && map.inBounds(nr, nc) &&
                isOddCell(nr, nc) &&
                map.cell(wr, wc) == CellType::Wall &&
                !inFrontier[wr][wc]) {
                inFrontier[wr][wc] = true;
                frontier.push_back(std::make_pair(wr, wc));
            }
        }
    };

    addFrontier(start.first, start.second);

    while (!frontier.empty()) {
        std::uniform_int_distribution<int> pickWall(
            0, static_cast<int>(frontier.size()) - 1);
        int index = pickWall(rng());
        std::pair<int, int> wall = frontier[index];
        frontier[index] = frontier.back();
        frontier.pop_back();

        int wr = wall.first;
        int wc = wall.second;
        if (map.cell(wr, wc) != CellType::Wall) {
            continue;
        }

        // 确定这堵墙两侧的通道格子。
        int r1, c1, r2, c2;
        if (wr % 2 == 1) {
            r1 = wr; c1 = wc - 1;
            r2 = wr; c2 = wc + 1;
        } else {
            r1 = wr - 1; c1 = wc;
            r2 = wr + 1; c2 = wc;
        }

        bool side1InMaze = map.cell(r1, c1) == CellType::Empty;
        bool side2InMaze = map.cell(r2, c2) == CellType::Empty;

        int nr, nc;
        if (side1InMaze && !side2InMaze) {
            nr = r2; nc = c2;
        } else if (!side1InMaze && side2InMaze) {
            nr = r1; nc = c1;
        } else {
            continue;
        }

        map.setCell(wr, wc, CellType::Empty);
        record(wr, wc);
        map.setCell(nr, nc, CellType::Empty);
        record(nr, nc);

        addFrontier(nr, nc);
    }
}

void MazeGenerator::generateKruskal(MazeMap& map) {
    // Kruskal：把每条“相邻通道之间的墙”看成边，用并查集避免成环。
    map.fill(CellType::Wall);

    std::vector<std::pair<int, int>> oddCells = collectOddCells(map);
    if (oddCells.empty()) {
        map.setCell(0, 0, CellType::Empty);
        record(0, 0);
        return;
    }

    int rows = map.rows();
    int cols = map.cols();

    std::vector<std::vector<int>> nodeId(rows, std::vector<int>(cols, -1));
    for (int i = 0; i < static_cast<int>(oddCells.size()); ++i) {
        nodeId[oddCells[i].first][oddCells[i].second] = i;
    }

    struct Edge {
        int a;
        int b;
        int wallR;
        int wallC;
    };

    std::vector<Edge> edges;
    for (std::pair<int, int> cell : oddCells) {
        int r = cell.first;
        int c = cell.second;

        if (c + 2 < cols) {
            edges.push_back({nodeId[r][c], nodeId[r][c + 2], r, c + 1});
        }
        if (r + 2 < rows) {
            edges.push_back({nodeId[r][c], nodeId[r + 2][c], r + 1, c});
        }
    }

    std::shuffle(edges.begin(), edges.end(), rng());

    UnionFind uf(static_cast<int>(oddCells.size()));
    for (const Edge& edge : edges) {
        if (uf.connected(edge.a, edge.b)) {
            continue;
        }

        uf.unite(edge.a, edge.b);

        map.setCell(edge.wallR, edge.wallC, CellType::Empty);
        record(edge.wallR, edge.wallC);

        std::pair<int, int> p1 = oddCells[edge.a];
        std::pair<int, int> p2 = oddCells[edge.b];

        if (map.cell(p1.first, p1.second) == CellType::Wall) {
            map.setCell(p1.first, p1.second, CellType::Empty);
            record(p1.first, p1.second);
        }
        if (map.cell(p2.first, p2.second) == CellType::Wall) {
            map.setCell(p2.first, p2.second, CellType::Empty);
            record(p2.first, p2.second);
        }
    }
}