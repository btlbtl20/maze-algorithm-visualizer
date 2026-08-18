#pragma once

#include <utility>
#include <vector>

// 地图网格类：保存迷宫所有格子的状态，以及起点和终点的位置。
// 地图编辑器、迷宫生成器、寻路器都只通过这个类读写数据。

enum class CellType {
    Wall = 0,     // 墙，不能通过
    Empty = 1,    // 空地，可以走
    Start = 2,    // 起点
    End = 3,      // 终点
    Visited = 4,  // 搜索过程中已经访问过
    Current = 5,  // 搜索过程中当前正在处理的格子
    Path = 6      // 最终找出的路径
};

class MazeMap {
public:
    MazeMap();                       // 默认构造，先创建一个 0x0 的空地图
    MazeMap(int rows, int cols);     // 创建 rows 行 cols 列的地图，初始全是空地

    void resize(int rows, int cols);               // 重建地图大小，并清空所有状态
    int rows() const;                              // 地图行数
    int cols() const;                              // 地图列数
    bool inBounds(int row, int col) const;         // 判断坐标是否越界

    CellType cell(int row, int col) const;         // 读取某个格子的类型
    void setCell(int row, int col, CellType type); // 修改某个格子的类型
    void fill(CellType type);                      // 把整张地图全部填成一种类型

    void setStart(int row, int col);               // 设置起点，旧起点会被清掉
    void setEnd(int row, int col);                 // 设置终点，旧终点会被清掉
    bool hasStart() const;                         // 是否已经有起点
    bool hasEnd() const;                           // 是否已经有终点
    std::pair<int, int> start() const;             // 返回起点坐标 (row, col)
    std::pair<int, int> end() const;               // 返回终点坐标 (row, col)

    // 清掉 Visited / Current / Path 标记，方便开始下一次搜索。
    // 墙、起点、终点会被保留。
    void clearSearchState();

private:
    std::vector<std::vector<CellType>> grid_; // 二维数组，grid_[row][col] 表示一个格子
    int startRow_ = -1;                       // 起点行，-1 表示还没有起点
    int startCol_ = -1;                       // 起点列
    int endRow_ = -1;                         // 终点行，-1 表示还没有终点
    int endCol_ = -1;                         // 终点列
};
