#include "Renderer.h"

#include <graphics.h>
#include <string>
#include <windows.h>

// 渲染器实现：所有 EasyX 绘图都放在这里。
// 主循环每次调用 beginFrame -> 画各种东西 -> endFrame，形成一帧画面。

namespace {
// 根据格子类型返回对应的颜色。
COLORREF colorForCell(CellType type) {
    switch (type) {
        case CellType::Wall:    return RGB(40, 40, 40);
        case CellType::Empty:   return RGB(245, 245, 245);
        case CellType::Start:   return RGB(76, 175, 80);
        case CellType::End:     return RGB(244, 67, 54);
        case CellType::Visited: return RGB(173, 216, 230);
        case CellType::Current: return RGB(255, 235, 59);
        case CellType::Path:    return RGB(255, 152, 0);
        default:                return RGB(200, 200, 200);
    }
}
} // namespace

void Renderer::init(int width, int height) {
    // 创建 EasyX 窗口，并开启批量绘图（双缓冲）。
    initgraph(width, height);
    SetWindowText(GetHWnd(), L"迷宫生成与寻路算法可视化系统");
    BeginBatchDraw();
}

void Renderer::shutdown() {
    // 结束批量绘图并关闭窗口。
    EndBatchDraw();
    closegraph();
}

void Renderer::beginFrame() {
    // 新一帧开始前，把屏幕清成背景色。
    setbkcolor(RGB(250, 250, 250));
    cleardevice();
}

void Renderer::endFrame() {
    // 把这一帧画好的内容一次性显示到屏幕，避免闪烁。
    FlushBatchDraw();
}

void Renderer::drawMap(const MazeMap& map, int cellSize, int originX,
                       int originY) {
    // 遍历每个格子，根据格子类型选颜色并画成一个小方块。
    for (int r = 0; r < map.rows(); ++r) {
        for (int c = 0; c < map.cols(); ++c) {
            int x = originX + c * cellSize;
            int y = originY + r * cellSize;

            setfillcolor(colorForCell(map.cell(r, c)));
            solidrectangle(x, y, x + cellSize, y + cellSize);
        }
    }
}

void Renderer::drawUI(const std::vector<Button>& buttons) {
    // 先设置按钮文字字体，再逐个绘制按钮。
    settextstyle(18, 0, L"Microsoft YaHei");

    for (const auto& b : buttons) {
        setfillcolor(RGB(220, 220, 220));
        setlinecolor(RGB(80, 80, 80));
        fillrectangle(b.x, b.y, b.x + b.w, b.y + b.h);

        settextcolor(RGB(30, 30, 30));
        outtextxy(b.x + 8, b.y + (b.h - 18) / 2, b.label.c_str());
    }
}

void Renderer::drawStatus(const std::wstring& text) {
    // 在窗口底部显示当前模式或提示文字。
    settextstyle(20, 0, L"Microsoft YaHei");
    settextcolor(RGB(50, 50, 50));
    outtextxy(20, 670, text.c_str());
}

void Renderer::drawStats(int visitedCount, int pathLength,
                         long long elapsedMs) {
    // 在右侧统计区显示搜索对比数据。
    settextstyle(18, 0, L"Microsoft YaHei");
    settextcolor(RGB(80, 80, 80));

    std::wstring line1 = L"访问节点: " + std::to_wstring(visitedCount);
    std::wstring line2 = L"路径长度: " + std::to_wstring(pathLength);
    std::wstring line3 = L"耗时: " + std::to_wstring(elapsedMs) + L" ms";

    outtextxy(900, 100, line1.c_str());
    outtextxy(900, 130, line2.c_str());
    outtextxy(900, 160, line3.c_str());
}