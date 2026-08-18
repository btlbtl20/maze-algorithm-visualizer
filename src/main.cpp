// ============================================================
// 迷宫生成与寻路算法可视化系统（EasyX）
//
// 怎么打开本项目：
// 1. 在文件资源管理器中打开 MazeVisualizer 文件夹。
// 2. 双击 MazeVisualizer.sln，Visual Studio 会自动打开它。
// 3. 或者先打开 Visual Studio 2022，再点“打开项目或解决方案”，
//    选择 MazeVisualizer.sln 文件。
// 4. 打开后，右侧“解决方案资源管理器”里会显示：
//    源文件（.cpp）和头文件（.h）。
// 5. 按 F5 编译并运行程序。
//
// 本机已安装 Visual Studio 2022 Community。
// ============================================================

#include <windows.h>
#include <graphics.h>
#include <conio.h>
#include <string>
#include <vector>

#include "MazeGenerator.h"
#include "MazeMap.h"
#include "PathFinder.h"
#include "Renderer.h"
#include "UI.h"

// 程序入口：创建窗口、初始化各个模块、进入主循环。
// 主循环要做三件事：处理鼠标键盘输入、推进动画、绘制当前画面。

struct AppState {
    bool running = true;      // false 时退出主循环
    bool mouseDown = false;   // 鼠标左键是否按住，用于拖拽画墙
    bool eraseMode = false;   // 当前是画墙还是擦墙
    bool settingEnd = false;  // 下一次左键点击用于设置终点
    bool editMode = true;     // 是否处于地图编辑模式
    bool playing = false;     // 是否正在播放生成/寻路动画
    bool generating = false;  // true=生成动画，false=寻路动画
    size_t frameIndex = 0;    // 当前动画播到第几帧
    ActionId currentAction = ActionId::None; // 最近一次点击的按钮动作
    SearchResult lastResult;  // 最近一次寻路结果，用于统计面板
    std::wstring message;     // 提示信息，比如“请先设置起点终点”
};

int main() {
    FreeConsole();
    // 窗口和地图的固定参数，后面画图时都会用到。
    constexpr int kWindowWidth = 1280;
    constexpr int kWindowHeight = 720;
    constexpr int kMapRows = 25;
    constexpr int kMapCols = 40;
    constexpr int kCellSize = 20;
    constexpr int kMapOriginX = 20;
    constexpr int kMapOriginY = 90;
    constexpr int kFrameDelayMs = 30;

    // 创建核心对象：地图、生成器、寻路器、渲染器、UI。
    MazeMap map(kMapRows, kMapCols);
    MazeGenerator generator;
    PathFinder finder;
    Renderer renderer;
    UI ui;
    AppState state;

    // 初始化按钮布局，并打开 EasyX 窗口。
    ui.buildDefaultLayout();
    renderer.init(kWindowWidth, kWindowHeight);

    // 开始播放生成动画：先生成完整迷宫，再从全墙地图逐帧回放。
    auto startGeneration = [&](GenerationAlgorithm algorithm) {
        state.playing = false;
        state.editMode = false;
        state.message.clear();

        generator.generate(map, algorithm);

        // 生成结果已经存在，这里重新从全墙开始播放动画。
        map.fill(CellType::Wall);
        state.generating = true;
        state.frameIndex = 0;
        state.playing = true;
    };

    // 开始播放寻路动画：先完整搜索，再清掉标记逐帧回放。
    auto startSearch = [&](SearchAlgorithm algorithm) {
        if (!map.hasStart() || !map.hasEnd()) {
            state.message = L"请先设置起点和终点：右键设起点，按 T 后左键设终点";
            state.editMode = true;
            state.playing = false;
            return;
        }

        state.playing = false;
        state.editMode = false;
        state.message.clear();

        state.lastResult = finder.find(map, algorithm);

        // 搜索过程已经标记过了，清掉后按 visitedOrder 重新播放。
        map.clearSearchState();
        state.generating = false;
        state.frameIndex = 0;
        state.playing = true;
    };

    // 根据按钮动作执行对应操作。
    auto applyAction = [&](ActionId action) {
        state.currentAction = action;

        switch (action) {
            case ActionId::EditMode:
                state.playing = false;
                state.editMode = true;
                state.message.clear();
                break;

            case ActionId::ClearWalls:
                state.playing = false;
                state.message.clear();
                map.fill(CellType::Empty);
                break;

            case ActionId::DFSGenerate:
                startGeneration(GenerationAlgorithm::DFS);
                break;

            case ActionId::PrimGenerate:
                startGeneration(GenerationAlgorithm::Prim);
                break;

            case ActionId::KruskalGenerate:
                startGeneration(GenerationAlgorithm::Kruskal);
                break;

            case ActionId::BFSSearch:
                startSearch(SearchAlgorithm::BFS);
                break;

            case ActionId::DFSSearch:
                startSearch(SearchAlgorithm::DFS);
                break;

            case ActionId::DijkstraSearch:
                startSearch(SearchAlgorithm::Dijkstra);
                break;

            case ActionId::AStarSearch:
                startSearch(SearchAlgorithm::AStar);
                break;

            default:
                break;
        }
    };

    // 鼠标像素坐标转地图格子坐标。
    auto cellAt = [&](int mx, int my) {
        int col = (mx - kMapOriginX) / kCellSize;
        int row = (my - kMapOriginY) / kCellSize;
        return std::make_pair(row, col);
    };

    // 左键画墙、擦墙或设置终点。
    auto paintCell = [&](int mx, int my) {
        std::pair<int, int> cell = cellAt(mx, my);
        int r = cell.first;
        int c = cell.second;
        if (!map.inBounds(r, c)) {
            return;
        }

        if (state.settingEnd) {
            map.setEnd(r, c);
            state.settingEnd = false;
            state.message.clear();
            return;
        }

        CellType type = map.cell(r, c);
        if (type == CellType::Start || type == CellType::End) {
            return; // 不要直接覆盖起点终点。
        }

        if (state.eraseMode) {
            map.setCell(r, c, CellType::Empty);
        } else {
            map.setCell(r, c, CellType::Wall);
        }
    };

    // 右键设置起点。
    auto placeStart = [&](int mx, int my) {
        std::pair<int, int> cell = cellAt(mx, my);
        if (map.inBounds(cell.first, cell.second)) {
            map.setStart(cell.first, cell.second);
            state.message.clear();
        }
    };

    // 动画播放：每帧把生成步骤或寻路步骤应用到地图上。
    auto advanceAnimation = [&]() {
        if (!state.playing) {
            return;
        }

        if (state.generating) {
            const std::vector<std::pair<int, int>>& steps =
                generator.animationSteps();
            if (state.frameIndex < steps.size()) {
                std::pair<int, int> p = steps[state.frameIndex];
                if (map.inBounds(p.first, p.second)) {
                    map.setCell(p.first, p.second, CellType::Empty);
                }
                ++state.frameIndex;
            } else {
                state.playing = false;
                state.editMode = true;
            }
        } else {
            const std::vector<std::pair<int, int>>& order =
                finder.visitedOrder();
            if (state.frameIndex < order.size()) {
                std::pair<int, int> p = order[state.frameIndex];
                CellType type = map.cell(p.first, p.second);
                if (type != CellType::Start && type != CellType::End) {
                    map.setCell(p.first, p.second, CellType::Visited);
                }
                ++state.frameIndex;
            } else {
                for (std::pair<int, int> p : finder.path()) {
                    CellType type = map.cell(p.first, p.second);
                    if (type != CellType::Start && type != CellType::End) {
                        map.setCell(p.first, p.second, CellType::Path);
                    }
                }
                state.playing = false;
                state.editMode = true;
            }
        }
    };

    ExMessage msg;
    ULONGLONG lastFrame = GetTickCount64();

    while (state.running) {
        // 处理 EasyX 的鼠标和键盘消息。
        while (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
            if (msg.message == WM_LBUTTONDOWN) {
                ActionId action = ui.handleClick(msg.x, msg.y);
                if (action != ActionId::None) {
                    applyAction(action);
                } else if (state.editMode) {
                    state.mouseDown = true;
                    paintCell(msg.x, msg.y);
                }
            } else if (msg.message == WM_MOUSEMOVE) {
                if (state.mouseDown && state.editMode) {
                    paintCell(msg.x, msg.y);
                }
            } else if (msg.message == WM_LBUTTONUP) {
                state.mouseDown = false;
            } else if (msg.message == WM_RBUTTONDOWN) {
                if (state.editMode) {
                    placeStart(msg.x, msg.y);
                }
            } else if (msg.message == WM_KEYDOWN) {
                switch (msg.vkcode) {
                    case 'E':
                        state.eraseMode = !state.eraseMode;
                        break;
                    case 'T':
                        state.settingEnd = !state.settingEnd;
                        break;
                    case 'C':
                        if (state.editMode) {
                            map.fill(CellType::Empty);
                            state.message.clear();
                        }
                        break;
                    case VK_ESCAPE:
                        state.running = false;
                        break;
                    default:
                        break;
                }
            }
        }

        // 按固定帧间隔推进动画。
        if (state.playing && GetTickCount64() - lastFrame >= kFrameDelayMs) {
            lastFrame = GetTickCount64();
            advanceAnimation();
        }

        // 生成当前状态栏文字。
        std::wstring status;
        if (state.playing) {
            if (state.generating) {
                status = L"生成中... 帧 ";
                status += std::to_wstring(static_cast<int>(state.frameIndex + 1));
                status += L" / ";
                status += std::to_wstring(
                    static_cast<int>(generator.animationSteps().size()));
            } else {
                status = L"寻路中... 帧 ";
                status += std::to_wstring(static_cast<int>(state.frameIndex + 1));
                status += L" / ";
                status += std::to_wstring(
                    static_cast<int>(finder.visitedOrder().size()));
            }
        } else if (!state.message.empty()) {
            status = state.message;
        } else if (state.editMode) {
            status = L"编辑模式：左键画墙，右键设起点，T 设终点，E 擦除，C 清空";
        } else {
            status = L"操作完成";
        }

        if (state.settingEnd) {
            status += L"  [正在设置终点]";
        } else if (state.eraseMode) {
            status += L"  [擦除模式]";
        }

        // 绘制当前这一帧。
        renderer.beginFrame();
        renderer.drawMap(map, kCellSize, kMapOriginX, kMapOriginY);
        renderer.drawUI(ui.buttons());
        renderer.drawStatus(status);
        renderer.drawStats(state.lastResult.visitedCount,
                           state.lastResult.pathLength,
                           state.lastResult.elapsedMs);
        renderer.endFrame();

        Sleep(1);
    }

    // 关闭窗口，程序结束。
    renderer.shutdown();
    return 0;
}