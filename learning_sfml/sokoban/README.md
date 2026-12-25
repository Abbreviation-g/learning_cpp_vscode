# Sokoban

基于 C++23、CMake 和 SFML 3.0.0 实现的推箱子游戏。游戏规则和操作灵感参考 [brendonso/Sokoban](https://github.com/brendonso/Sokoban)，关卡由本项目自制文本地图组成，人物、墙壁、地板和箱子均由 SFML 图形形状绘制，不依赖或复制参考仓库的图片与字体资源。

## 构建与运行

在 `sokoban/` 目录中运行：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target sokoban
.\build\mingw\bin\sokoban.exe
```

SFML 3.0.0 由 CMake FetchContent 获取。缺少系统字体时，可设置 `SOKOBAN_FONT_PATH` 指向 `.ttf` 字体文件。

## 操作

| 按键 | 操作 |
| --- | --- |
| 方向键或 WASD | 移动和推箱子 |
| E | 朝当前面向前进一步，并尝试把身后的箱子拉到原位置 |
| R 或 Backspace | 撤销上一步 |
| V | 重开当前地图 |
| N | 随机选择内置地图或生成新地图 |
| Esc | 退出 |

自制地图位于 `resources/maps.txt`。随机地图从可解的完成状态反向执行合法推箱步骤生成。
