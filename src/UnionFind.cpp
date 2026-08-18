#include "UnionFind.h"

#include <utility>

// 并查集的实现：初始化、找代表元素、路径压缩、按秩合并。
// 三个操作都用同一个 parent_ / rank_。

UnionFind::UnionFind(int n) : parent_(n), rank_(n, 0) {
    // 每个元素一开始都是自己的根。
    for (int i = 0; i < n; ++i) {
        parent_[i] = i;
    }
}

int UnionFind::find(int x) {
    // 递归找根，同时把路径上的节点直接挂到根上（路径压缩）。
    if (parent_[x] != x) {
        parent_[x] = find(parent_[x]);
    }
    return parent_[x];
}

void UnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);

    if (ra == rb) {
        return; // 已经连通，不需要合并。
    }

    // 按秩合并：矮树挂到高树下面。
    if (rank_[ra] < rank_[rb]) {
        std::swap(ra, rb);
    }
    parent_[rb] = ra;

    // 两棵树一样高时，合并后的树高度 +1。
    if (rank_[ra] == rank_[rb]) {
        ++rank_[ra];
    }
}

bool UnionFind::connected(int a, int b) {
    return find(a) == find(b);
}