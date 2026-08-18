#include "UI.h"

// UI 实现：负责创建按钮，并根据鼠标坐标判断点了哪个按钮。

bool Button::contains(int mx, int my) const {
    // 鼠标坐标在按钮的矩形范围内就说明点中了。
    return mx >= x && mx < x + w && my >= y && my < y + h;
}

void UI::buildDefaultLayout() {
    // 每次重新生成布局前先清空旧按钮。
    buttons_.clear();

    // add 是一个局部小工具，用来简化“创建按钮并加入列表”的代码。
    auto add = [this](int x, int y, int w, int h, const wchar_t* label,
                      ActionId id) {
        Button button;
        button.x = x;
        button.y = y;
        button.w = w;
        button.h = h;
        button.label = label;
        button.id = id;
        buttons_.push_back(button);
    };

    // 答案：1280x720 窗口可以这样排：
    // 第一行 y=10：Edit(20) Clear(120) BFS(360) DFS(460) Dijkstra(560) A*(670)
    // 第二行 y=50：DFS Gen(20) Prim Gen(120) Kruskal Gen(220)
    // 地图从 y=90 开始，所以按钮不要超过 y=80。
    // 如果窗口尺寸不同，就按相同间距重新计算 x、y。
    add(20, 10, 90, 30, L"Edit", ActionId::EditMode);
    add(120, 10, 90, 30, L"Clear", ActionId::ClearWalls);

    add(20, 50, 90, 30, L"DFS Gen", ActionId::DFSGenerate);
    add(120, 50, 90, 30, L"Prim Gen", ActionId::PrimGenerate);
    add(220, 50, 110, 30, L"Kruskal Gen", ActionId::KruskalGenerate);

    add(360, 10, 90, 30, L"BFS", ActionId::BFSSearch);
    add(460, 10, 90, 30, L"DFS", ActionId::DFSSearch);
    add(560, 10, 100, 30, L"Dijkstra", ActionId::DijkstraSearch);
    add(670, 10, 90, 30, L"A*", ActionId::AStarSearch);
}

const std::vector<Button>& UI::buttons() const {
    // 返回按钮列表，渲染器会遍历它来绘制。
    return buttons_;
}

ActionId UI::handleClick(int mx, int my) const {
    // 遍历所有按钮，返回第一个被点中的按钮对应的动作。
    for (const auto& button : buttons_) {
        if (button.contains(mx, my)) {
            return button.id;
        }
    }
    // 什么都没点中。
    return ActionId::None;
}