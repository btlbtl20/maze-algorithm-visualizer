#pragma once

#include <string>
#include <vector>

// UI 模块：负责界面上的按钮。
// 每个按钮保存自己的位置、大小、文字和动作编号，主程序点击后根据动作编号切换模式。

enum class ActionId {
    None = -1,       // 没有点中任何按钮
    EditMode = 0,    // 进入地图编辑模式
    ClearWalls,      // 清空墙
    DFSGenerate,     // DFS 生成迷宫
    PrimGenerate,    // Prim 生成迷宫
    KruskalGenerate, // Kruskal 生成迷宫
    BFSSearch,       // BFS 寻路
    DFSSearch,       // DFS 寻路
    DijkstraSearch,  // Dijkstra 寻路
    AStarSearch      // A* 寻路
};

struct Button {
    int x = 0;              // 按钮左上角 x
    int y = 0;              // 按钮左上角 y
    int w = 0;              // 按钮宽度
    int h = 0;              // 按钮高度
    std::wstring label;     // 按钮文字
    ActionId id = ActionId::None; // 点击后要执行的动作

    bool contains(int mx, int my) const; // 判断鼠标坐标是否落在按钮内
};

class UI {
public:
    void buildDefaultLayout();                      // 创建一排默认按钮
    const std::vector<Button>& buttons() const;     // 返回所有按钮，供绘制
    ActionId handleClick(int mx, int my) const;     // 根据鼠标坐标返回点击的动作

private:
    std::vector<Button> buttons_; // 所有按钮
};
