#pragma once

#include <vector>

// 并查集：用来管理“哪些元素属于同一个集合”。
// Kruskal 生成迷宫时，用它判断两个格子是否已经连通。

class UnionFind {
public:
    explicit UnionFind(int n); // 初始化 n 个独立集合

    // 返回 x 所在集合的代表元素，顺便做路径压缩。
    int find(int x);

    // 把 a 和 b 所在的两个集合合并成一个。
    void unite(int a, int b);

    // 判断 a 和 b 是否已经连通（在同一个集合里）。
    bool connected(int a, int b) ;

private:
    std::vector<int> parent_; // parent_[i] 是 i 的父节点
    std::vector<int> rank_;   // rank_[i] 是集合的高度，用于合并时保持平衡
};
