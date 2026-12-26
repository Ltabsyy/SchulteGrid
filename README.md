# Schulte Grid

舒尔特方格，是通过按顺序点击数字以测试注意力的一个小游戏。

## 操作说明

1.开局通过鼠标或按数字键选择难度，数字键总选择普通难度

2.各难度说明：

- Lowest 最低 仅显示之后的3个方块
- Easy 简单 已完成数字消失
- Normal 普通
- Hard- 简单打乱 简单版打乱难度
- Hard 打乱 每完成一个数字都重新打乱全部数字
- Blind- 简单盲玩 简单版盲玩难度
- Blind 盲玩 仅开局和终局能看到数字

3.Ctrl+滚轮调整大小

4.按R重玩一局

## XEGE Native 构建（macOS / Linux）

使用已解压的 XEGE 26.12 Native SDK、CMake 3.20+ 与 C++17 编译器。
macOS 使用 AppleClang（Intel / Apple Silicon）；Linux 使用 GCC 或 Clang、Cairo 与 X11 开发库（Debian/Ubuntu：`libcairo2-dev libx11-dev pkg-config`）。
Linux 需原生 X11 或 XWayland 图形会话；无需 Wine、MinGW 交叉工具链。

```sh
cmake -S . -B build -DEGE_SDK_DIR=/path/to/ege-26.12.0 -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

在 `build` 目录中运行生成的程序（例如 `./build/SchulteGrid`）。Windows 原有编译方式、DPI 初始化和游戏交互均保留。

原生模式按照 macOS 主屏幕逻辑尺寸 / Linux X11 默认屏幕尺寸选择棋盘大小；若无法读取实际屏幕尺寸，程序会输出错误并退出，不使用固定分辨率。
