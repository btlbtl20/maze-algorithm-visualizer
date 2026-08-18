#pragma once

#include <utility>
#include <vector>

#include "MazeMap.h"

// 迷宫生成器：负责 DFS 回溯、Prim、Kruskal 三种生成算法。
// generate() 会一次性生成完整迷宫，同时把每一步格子变化记录到
// animationSteps()，主程序可以按顺序播放这些变化形成动画。

enum class GenerationAlgorithm {
    DFS,     // DFS 回溯法
    Prim,    // Prim 算法
    Kruskal  // Kruskal 算法
};

struct GenerationResult {
    int totalSteps = 0;      // 动画总帧数，也就是总共改变了多少个格子
    long long elapsedMs = 0; // 生成算法实际消耗的时间（毫秒）
};

class MazeGenerator {
public:
    // 运行一次完整的迷宫生成。
    // 生成过程中每个格子的变化都会保存到 animationSteps() 里。
    GenerationResult generate(MazeMap& map, GenerationAlgorithm algorithm);

    // 返回生成过程的格子变化序列，供动画逐帧播放。
    const std::vector<std::pair<int, int>>& animationSteps() const;

private:
    void generateDFS(MazeMap& map);     // DFS 回溯生成
    void generatePrim(MazeMap& map);    // Prim 生成
    void generateKruskal(MazeMap& map); // Kruskal 生成

    // 记录一次格子变化，保存到 steps_ 里。
    void record(int row, int col);

    std::vector<std::pair<int, int>> steps_; // 动画帧序列，每项是一个坐标 (row, col)
};
