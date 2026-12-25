#include "SokobanGame.hpp"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        SokobanGame game;
        game.run();
    }
    catch (const std::exception& exception)
    {
        std::cerr << "无法启动 Sokoban：" << exception.what() << '\n';
        return 1;
    }

    return 0;
}
