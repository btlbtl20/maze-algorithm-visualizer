#include "MazeMap.h"

// 这里是 MazeMap 类的方法实现，把 .h 里声明的功能具体写出来。

MazeMap::MazeMap() : MazeMap(0, 0) {}

MazeMap::MazeMap(int rows, int cols) {
    // 调用 resize 创建指定大小的地图。
    resize(rows, cols);
}

void MazeMap::resize(int rows, int cols) {
    // 重新创建二维数组，所有格子初始为空地，并清空起点终点。
    grid_.assign(rows, std::vector<CellType>(cols, CellType::Empty));
    startRow_ = -1;
    startCol_ = -1;
    endRow_ = -1;
    endCol_ = -1;
}

int MazeMap::rows() const {
    // 外层 vector 的个数就是行数。
    return static_cast<int>(grid_.size());
}

int MazeMap::cols() const {
    // 任取一行，里面元素的个数就是列数；地图为空时返回 0。
    return grid_.empty() ? 0 : static_cast<int>(grid_[0].size());
}

bool MazeMap::inBounds(int row, int col) const {
    // 坐标必须同时满足行和列都在范围内。
    return row >= 0 && row < rows() && col >= 0 && col < cols();
}

CellType MazeMap::cell(int row, int col) const {
    // 直接按下标读取格子。
    return grid_[row][col];
}

void MazeMap::setCell(int row, int col, CellType type) {
    // 越界时忽略这次修改。
    if (!inBounds(row, col)) {
        return;
    }
    grid_[row][col] = type;
}

void MazeMap::fill(CellType type) {
    // 双循环遍历所有格子，全部改成 type。
    for (auto& row : grid_) {
        for (auto& cell : row) {
            cell = type;
        }
    }
    // 整张地图被重填后，旧起点终点也一起清掉。
    startRow_ = -1;
    startCol_ = -1;
    endRow_ = -1;
    endCol_ = -1;
}

void MazeMap::setStart(int row, int col) {
    if (!inBounds(row, col)) {
        return;
    }
    // 如果已经有旧起点，先把旧起点恢复成空地。
    if (startRow_ >= 0) {
        setCell(startRow_, startCol_, CellType::Empty);
    }
    // 再记录新起点并写入地图。
    startRow_ = row;
    startCol_ = col;
    setCell(row, col, CellType::Start);
}

void MazeMap::setEnd(int row, int col) {
    if (!inBounds(row, col)) {
        return;
    }
    // 和 setStart 一样，先清掉旧终点，再设置新终点。
    if (endRow_ >= 0) {
        setCell(endRow_, endCol_, CellType::Empty);
    }
    endRow_ = row;
    endCol_ = col;
    setCell(row, col, CellType::End);
}

bool MazeMap::hasStart() const {
    // startRow_ 为 -1 就表示没有起点。
    return startRow_ >= 0;
}

bool MazeMap::hasEnd() const {
    // endRow_ 为 -1 就表示没有终点。
    return endRow_ >= 0;
}

std::pair<int, int> MazeMap::start() const {
    return std::make_pair(startRow_, startCol_);
}

std::pair<int, int> MazeMap::end() const {
    return std::make_pair(endRow_, endCol_);
}

void MazeMap::clearSearchState() {
    // 遍历所有格子，只把搜索时产生的 Visited / Current / Path 改回空地。
    for (auto& row : grid_) {
        for (auto& cell : row) {
            if (cell == CellType::Visited ||
                cell == CellType::Current ||
                cell == CellType::Path) {
                cell = CellType::Empty;
            }
        }
    }
}
