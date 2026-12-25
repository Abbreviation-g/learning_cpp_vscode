# Tetris

使用 CMake 和 SFML 3.0.0 构建的俄罗斯方块小游戏。项目通过 CMake FetchContent 获取 SFML，不需要手动安装 SFML。该目录既可以独立构建，也可以由上层 `learning_sfml` 工程通过 `add_subdirectory` 构建。

## 构建与运行

在项目目录中运行：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target tetris
.\build\mingw\bin\tetris.exe
```

程序使用系统字体显示界面文字。如果未自动找到字体，可将 `TETRIS_FONT_PATH` 设置为 `.ttf` 字体文件的完整路径。

## 操作

| 按键 | 操作 |
| --- | --- |
| 左 / 右方向键 | 左右移动 |
| 上方向键或 X | 顺时针旋转 |
| Z | 逆时针旋转 |
| 下方向键 | 软降 |
| 空格 | 硬降 |
| P | 暂停或继续 |
| R | 重新开始 |
| Esc | 退出 |

游戏包含七种方块、预览方块、落影提示、消行计分、逐级加速和游戏结束检测。
