#pragma once

#include <string>
#include <vector>

#include <graphics.h>

#include "MazeMap.h"
#include "UI.h"

// 渲染器：负责把所有东西画到 EasyX 窗口上。
// 使用双缓冲（BeginBatchDraw / FlushBatchDraw）避免画面闪烁。

class Renderer {
public:
    void init(int width, int height);  // 创建窗口并开启双缓冲
    void shutdown();                   // 关闭窗口

    void beginFrame();                 // 开始一帧：清空画面
    void endFrame();                   // 结束一帧：把画好的内容一次性显示

    // 把整张地图画成一个个小方块。
    void drawMap(const MazeMap& map, int cellSize, int originX, int originY);

    // 绘制所有按钮和按钮文字。
    void drawUI(const std::vector<Button>& buttons);

    // 在窗口上显示状态文字。
    void drawStatus(const std::wstring& text);

    // 绘制搜索统计，用于算法对比面板。
    void drawStats(int visitedCount, int pathLength, long long elapsedMs);

private:
    // 答案：在这里保存你常用的颜色，例如：
    COLORREF wallColor_   = RGB(40, 40, 40);
    COLORREF emptyColor_  = RGB(245, 245, 245);
    COLORREF startColor_  = RGB(76, 175, 80);
    COLORREF endColor_    = RGB(244, 67, 54);
    COLORREF visitedColor_ = RGB(173, 216, 230);
    COLORREF currentColor_ = RGB(255, 235, 59);
    COLORREF pathColor_    = RGB(255, 152, 0);
};