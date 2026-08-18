#include "PathFinder.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <queue>
#include <stack>
#include <utility>
#include <vector>

// 寻路器实现：四种搜索算法都负责扩展格子、记录访问顺序、回溯路径。

using Clock = std::chrono::steady_clock;

namespace {
const int kDirR[4] = {-1, 1, 0, 0};
const int kDirC[4] = {0, 0, -1, 1};

// Dijkstra 优先队列节点：按 cost 从小到大取。
struct DijkstraNode {
    int cost;
    int r;
    int c;

    bool operator>(const DijkstraNode& other) const {
        return cost > other.cost;
    }
};

// A* 优先队列节点：cost 保存 F = G + H。
struct AStarNode {
    int cost;
    int r;
    int c;

    bool operator>(const AStarNode& other) const {
        return cost > other.cost;
    }
};

int manhattan(int r1, int c1, int r2, int c2) {
    return std::abs(r1 - r2) + std::abs(c1 - c2);
}
} // namespace

SearchResult PathFinder::find(MazeMap& map, SearchAlgorithm algorithm,
                              StepCallback onStep) {
    // 清空上一次搜索留下的数据。
    visitedOrder_.clear();
    path_.clear();
    visitedCount_ = 0;
    map.clearSearchState();

    SearchResult result;
    // 没有起点或终点时直接返回空结果。
    if (!map.hasStart() || !map.hasEnd()) {
        return result;
    }

    const auto begin = Clock::now();
    // 根据算法类型调用对应的搜索函数。
    bool found = false;
    switch (algorithm) {
        case SearchAlgorithm::BFS:
            found = searchBFS(map, onStep);
            break;
        case SearchAlgorithm::DFS:
            found = searchDFS(map, onStep);
            break;
        case SearchAlgorithm::Dijkstra:
            found = searchDijkstra(map, onStep);
            break;
        case SearchAlgorithm::AStar:
            found = searchAStar(map, onStep);
            break;
    }
    const auto end = Clock::now();

    // 把搜索结果整理成 SearchResult 返回。
    result.found = found;
    result.visitedCount = visitedCount_;
    result.pathLength = static_cast<int>(path_.size());
    result.elapsedMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count();
    return result;
}

const std::vector<std::pair<int, int>>& PathFinder::visitedOrder() const {
    return visitedOrder_;
}

const std::vector<std::pair<int, int>>& PathFinder::path() const {
    return path_;
}

void PathFinder::reconstructPath(
    MazeMap& map,
    const std::vector<std::vector<std::pair<int, int>>>& parent,
    int endRow, int endCol) {
    // 从终点通过 parent 一路找回起点，再反转得到正序路径。
    std::vector<std::pair<int, int>> cells;
    int r = endRow;
    int c = endCol;

    while (r >= 0 && c >= 0) {
        cells.push_back(std::make_pair(r, c));
        std::pair<int, int> prev = parent[r][c];
        r = prev.first;
        c = prev.second;
        if (prev.first == -1 && prev.second == -1) {
            break;
        }
    }

    std::reverse(cells.begin(), cells.end());
    path_ = cells;

    // 把路径上的格子标记成 Path，起点和终点保持原样。
    for (std::pair<int, int> p : path_) {
        CellType type = map.cell(p.first, p.second);
        if (type != CellType::Start && type != CellType::End) {
            map.setCell(p.first, p.second, CellType::Path);
        }
    }
}

bool PathFinder::searchBFS(MazeMap& map, StepCallback onStep) {
    // BFS：先进先出，逐层向外扩展。
    int rows = map.rows();
    int cols = map.cols();
    std::pair<int, int> start = map.start();
    std::pair<int, int> end = map.end();

    std::queue<std::pair<int, int>> q;
    std::vector<std::vector<bool>> visited(
        rows, std::vector<bool>(cols, false));
    std::vector<std::vector<std::pair<int, int>>> parent(
        rows, std::vector<std::pair<int, int>>(cols, std::make_pair(-1, -1)));

    q.push(start);
    visited[start.first][start.second] = true;

    while (!q.empty()) {
        std::pair<int, int> cur = q.front();
        q.pop();

        int r = cur.first;
        int c = cur.second;

        visitedOrder_.push_back(std::make_pair(r, c));
        ++visitedCount_;

        CellType type = map.cell(r, c);
        if (type != CellType::Start && type != CellType::End) {
            map.setCell(r, c, CellType::Visited);
        }
        if (onStep) {
            onStep(r, c);
        }

        if (r == end.first && c == end.second) {
            reconstructPath(map, parent, r, c);
            return true;
        }

        for (int k = 0; k < 4; ++k) {
            int nr = r + kDirR[k];
            int nc = c + kDirC[k];
            if (map.inBounds(nr, nc) && !visited[nr][nc] &&
                map.cell(nr, nc) != CellType::Wall) {
                parent[nr][nc] = std::make_pair(r, c);
                visited[nr][nc] = true;
                q.push(std::make_pair(nr, nc));
            }
        }
    }

    return false;
}

bool PathFinder::searchDFS(MazeMap& map, StepCallback onStep) {
    // DFS：后进先出，先往一个方向走到底再回头。
    int rows = map.rows();
    int cols = map.cols();
    std::pair<int, int> start = map.start();
    std::pair<int, int> end = map.end();

    std::stack<std::pair<int, int>> st;
    std::vector<std::vector<bool>> visited(
        rows, std::vector<bool>(cols, false));
    std::vector<std::vector<std::pair<int, int>>> parent(
        rows, std::vector<std::pair<int, int>>(cols, std::make_pair(-1, -1)));

    st.push(start);
    visited[start.first][start.second] = true;

    while (!st.empty()) {
        std::pair<int, int> cur = st.top();
        st.pop();

        int r = cur.first;
        int c = cur.second;

        visitedOrder_.push_back(std::make_pair(r, c));
        ++visitedCount_;

        CellType type = map.cell(r, c);
        if (type != CellType::Start && type != CellType::End) {
            map.setCell(r, c, CellType::Visited);
        }
        if (onStep) {
            onStep(r, c);
        }

        if (r == end.first && c == end.second) {
            reconstructPath(map, parent, r, c);
            return true;
        }

        for (int k = 0; k < 4; ++k) {
            int nr = r + kDirR[k];
            int nc = c + kDirC[k];
            if (map.inBounds(nr, nc) && !visited[nr][nc] &&
                map.cell(nr, nc) != CellType::Wall) {
                parent[nr][nc] = std::make_pair(r, c);
                visited[nr][nc] = true;
                st.push(std::make_pair(nr, nc));
            }
        }
    }

    return false;
}

bool PathFinder::searchDijkstra(MazeMap& map, StepCallback onStep) {
    // Dijkstra：按当前最短代价优先扩展。
    int rows = map.rows();
    int cols = map.cols();
    std::pair<int, int> start = map.start();
    std::pair<int, int> end = map.end();

    const int kInf = std::numeric_limits<int>::max() / 2;

    std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, kInf));
    std::vector<std::vector<std::pair<int, int>>> parent(
        rows, std::vector<std::pair<int, int>>(cols, std::make_pair(-1, -1)));

    std::priority_queue<DijkstraNode, std::vector<DijkstraNode>,
                        std::greater<DijkstraNode>>
        pq;

    dist[start.first][start.second] = 0;
    pq.push({0, start.first, start.second});

    while (!pq.empty()) {
        DijkstraNode node = pq.top();
        pq.pop();

        int r = node.r;
        int c = node.c;

        // 过期数据：当前出队的代价已经不是最新最短距离。
        if (node.cost > dist[r][c]) {
            continue;
        }

        visitedOrder_.push_back(std::make_pair(r, c));
        ++visitedCount_;

        CellType type = map.cell(r, c);
        if (type != CellType::Start && type != CellType::End) {
            map.setCell(r, c, CellType::Visited);
        }
        if (onStep) {
            onStep(r, c);
        }

        if (r == end.first && c == end.second) {
            reconstructPath(map, parent, r, c);
            return true;
        }

        for (int k = 0; k < 4; ++k) {
            int nr = r + kDirR[k];
            int nc = c + kDirC[k];
            if (map.inBounds(nr, nc) &&
                map.cell(nr, nc) != CellType::Wall &&
                dist[nr][nc] > node.cost + 1) {
                dist[nr][nc] = node.cost + 1;
                parent[nr][nc] = std::make_pair(r, c);
                pq.push({dist[nr][nc], nr, nc});
            }
        }
    }

    return false;
}

bool PathFinder::searchAStar(MazeMap& map, StepCallback onStep) {
    // A*：F = G + H，H 用曼哈顿距离估算到终点的距离。
    int rows = map.rows();
    int cols = map.cols();
    std::pair<int, int> start = map.start();
    std::pair<int, int> end = map.end();

    const int kInf = std::numeric_limits<int>::max() / 2;

    std::vector<std::vector<int>> g(rows, std::vector<int>(cols, kInf));
    std::vector<std::vector<std::pair<int, int>>> parent(
        rows, std::vector<std::pair<int, int>>(cols, std::make_pair(-1, -1)));

    std::priority_queue<AStarNode, std::vector<AStarNode>,
                        std::greater<AStarNode>>
        pq;

    int startH = manhattan(start.first, start.second, end.first, end.second);
    g[start.first][start.second] = 0;
    pq.push({startH, start.first, start.second});

    while (!pq.empty()) {
        AStarNode node = pq.top();
        pq.pop();

        int r = node.r;
        int c = node.c;

        int currentH = manhattan(r, c, end.first, end.second);
        if (node.cost > g[r][c] + currentH) {
            continue;
        }

        visitedOrder_.push_back(std::make_pair(r, c));
        ++visitedCount_;

        CellType type = map.cell(r, c);
        if (type != CellType::Start && type != CellType::End) {
            map.setCell(r, c, CellType::Visited);
        }
        if (onStep) {
            onStep(r, c);
        }

        if (r == end.first && c == end.second) {
            reconstructPath(map, parent, r, c);
            return true;
        }

        for (int k = 0; k < 4; ++k) {
            int nr = r + kDirR[k];
            int nc = c + kDirC[k];
            if (map.inBounds(nr, nc) &&
                map.cell(nr, nc) != CellType::Wall &&
                g[nr][nc] > g[r][c] + 1) {
                g[nr][nc] = g[r][c] + 1;
                parent[nr][nc] = std::make_pair(r, c);
                int h = manhattan(nr, nc, end.first, end.second);
                pq.push({g[nr][nc] + h, nr, nc});
            }
        }
    }

    return false;
}