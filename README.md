# Maze Visualizer (EasyX)

基于 C++17 和 EasyX 的迷宫生成与寻路算法可视化项目，可在 Windows 桌面窗口里观察 DFS / Prim / Kruskal 生成迷宫，以及 BFS / DFS / Dijkstra / A* 的搜索过程。

## 已实现功能

- 地图编辑：左键画墙、右键设起点、按 T 后左键设终点、按 E 擦除、按 C 清空
- 迷宫生成：DFS 回溯、Prim、Kruskal（并查集）
- 寻路动画：BFS、DFS、Dijkstra、A*（F = G + H，曼哈顿启发式）
- 统计面板：访问节点数、路径长度、耗时
- 双缓冲渲染，动画不闪烁

## 如何运行

1. 用 Visual Studio 2022 打开 `MazeVisualizer.sln`。
2. 确认本机已安装 EasyX。
3. 按 F5 编译并运行。

也可以直接运行 `x64\Debug\MazeVisualizer.exe`。

## 操作说明

- 左键拖拽：画墙；按 `E` 切换擦除模式后可拖拽擦墙
- 右键点击：设置起点
- 按 `T` 进入设置终点模式，再左键点击设置终点
- 按 `C` 清空地图
- 顶部按钮：`Edit` 编辑模式、`Clear` 清空、`DFS Gen` / `Prim Gen` / `Kruskal Gen` 生成迷宫
- 顶部按钮：`BFS` / `DFS` / `Dijkstra` / `A*` 开始对应寻路动画

## 目录结构

```text
MazeVisualizer/
├── MazeVisualizer.sln
├── MazeVisualizer.vcxproj
├── README.md
└── src/
    ├── main.cpp            # 程序入口、消息循环、模式切换
    ├── MazeMap.h/.cpp      # 地图网格、起点终点、状态清理
    ├── MazeGenerator.h/.cpp # DFS / Prim / Kruskal 生成
    ├── PathFinder.h/.cpp   # BFS / DFS / Dijkstra / A* 寻路
    ├── UnionFind.h/.cpp    # Kruskal 生成用的并查集
    ├── UI.h/.cpp           # 按钮布局与点击命中
    └── Renderer.h/.cpp     # EasyX 绘制与双缓冲
```

## 模块说明

| 文件 | 职责 |
| --- | --- |
| MazeMap | 存储网格、起点终点、搜索标记，提供编辑接口 |
| MazeGenerator | 三种生成算法，把每一步格子变化记录成动画帧 |
| PathFinder | 四种寻路算法，记录访问顺序、路径和统计 |
| UnionFind | 并查集，Kruskal 生成时使用 |
| UI | 按钮、点击命中、布局 |
| Renderer | 地图/按钮/文字绘制，双缓冲 |
| main | 把模块串起来：输入、动画播放、模式切换 |

## 后续可扩展

- 动态障碍：寻路过程中实时添加/删除墙并重新搜索
- 对比分析：同一地图多次搜索后横向比较
- 多终点、带权地形（草地/沼泽不同代价）