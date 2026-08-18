#pragma once

#include <functional>
#include <utility>
#include <vector>

#include "MazeMap.h"

// 寻路器：负责 BFS、DFS、Dijkstra、A* 四种搜索算法。
// find() 会跑完一次搜索，同时记录访问顺序，主程序可以逐帧播放动画。

enum class SearchAlgorithm {
    BFS,      // 广度优先
    DFS,      // 深度优先
    Dijkstra, // 迪杰斯特拉
    AStar     // A* 算法
};

struct SearchResult {
    bool found = false;      // 是否找到了终点
    int visitedCount = 0;    // 一共访问了多少个格子
    int pathLength = 0;      // 最终路径长度（格子数）
    long long elapsedMs = 0; // 搜索耗时（毫秒）
};

class PathFinder {
public:
    // 每次搜索到一个新格子时调用的回调，用于实时绘制动画。
    using StepCallback = std::function<void(int row, int col)>;

    // 运行一次完整搜索，开始前会清掉上一次的搜索标记。
    SearchResult find(MazeMap& map, SearchAlgorithm algorithm,
                      StepCallback onStep = {});

    // 按扩展顺序保存的格子坐标，供动画播放。
    const std::vector<std::pair<int, int>>& visitedOrder() const;

    // 从起点到终点的最终路径。
    const std::vector<std::pair<int, int>>& path() const;

private:
    bool searchBFS(MazeMap& map, StepCallback onStep);      // BFS 搜索
    bool searchDFS(MazeMap& map, StepCallback onStep);      // DFS 搜索
    bool searchDijkstra(MazeMap& map, StepCallback onStep); // Dijkstra 搜索
    bool searchAStar(MazeMap& map, StepCallback onStep);    // A* 搜索

    // parent[r][c] 记录从哪个格子走到 (r, c)，用于最后回溯路径。
    // map 不是 const，因为最后要把路径格子标记成 CellType::Path。
    void reconstructPath(
        MazeMap& map,
        const std::vector<std::vector<std::pair<int, int>>>& parent,
        int endRow, int endCol);

    std::vector<std::pair<int, int>> visitedOrder_; // 访问顺序，用于动画
    std::vector<std::pair<int, int>> path_;         // 最终路径
    int visitedCount_ = 0;                          // 访问过的格子数量
};