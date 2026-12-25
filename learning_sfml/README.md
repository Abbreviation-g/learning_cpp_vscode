# learning_sfml

`tetris/` 和 `sokoban/` 是本目录下的独立游戏子项目。可以从本目录构建整个工程，也可以分别进入子项目目录单独构建。

## 构建整个工程

```powershell
cmake -S . -B build
cmake --build build --target tetris
cmake --build build --target sokoban
```

## 单独构建 tetris

在 `tetris/` 目录中运行：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target tetris
.\build\mingw\bin\tetris.exe
```

两种方式都会使用 SFML 3.0.0。

Sokoban 单独构建时，在 `sokoban/` 目录运行：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target sokoban
.\build\mingw\bin\sokoban.exe
```
