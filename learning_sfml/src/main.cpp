#include "TetrisGame.hpp"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        // 创建游戏并启动主循环，直到窗口关闭。
        TetrisGame game;
        game.run();
    }
    catch (const std::exception& exception)
    {
        // 初始化或运行失败时输出错误原因，并以非零状态结束程序。
        std::cerr << "Unable to start Tetris: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
