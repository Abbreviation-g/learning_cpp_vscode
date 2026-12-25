#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <random>
#include <string>
#include <vector>

class SokobanGame
{
public:
    // 创建窗口、加载字体和关卡资源，并载入默认地图。
    SokobanGame();

    // 持续处理输入并绘制游戏界面，直到窗口关闭。
    void run();

private:
    // 地图坐标、地图文本行和一次可撤销的游戏状态。
    using Position = sf::Vector2i;
    using MapRows = std::vector<std::string>;

    struct Snapshot
    {
        Position player;
        std::vector<Position> crates;
        Position facing;
        int moves{};
        int pushes{};
        int pulls{};
    };

    // 窗口与棋盘的布局常量。
    static constexpr int WindowWidth = 1040;
    static constexpr int WindowHeight = 760;
    static constexpr float TileSize = 54.F;
    static constexpr float BoardLeft = 36.F;
    static constexpr float BoardTop = 112.F;

    // 读取地图资源、载入关卡或生成新的随机关卡。
    [[nodiscard]] static std::vector<MapRows> readMaps(const std::string& path);
    void loadMap(const MapRows& rows);
    void createRandomMap();
    [[nodiscard]] MapRows saveCurrentMap() const;
    void startRandomMap();
    void restartMap();

    // 处理按键、移动玩家、记录撤销状态并检测胜利条件。
    void processEvents();
    void handleKeyPressed(sf::Keyboard::Key key);
    [[nodiscard]] bool movePlayer(Position direction, bool pullCrate = false);
    void rememberState(Position previousFacing);
    void undoMove();
    void updateWinState();

    // 提供墙壁、箱子、可行走区域和可达性查询。
    [[nodiscard]] bool isWall(Position position) const;
    [[nodiscard]] bool hasCrate(Position position) const;
    [[nodiscard]] bool canWalk(Position position,
                               const std::vector<Position>& crates) const;
    [[nodiscard]] bool canReach(Position start, Position target,
                                const std::vector<Position>& crates) const;
    [[nodiscard]] bool isGoal(Position position) const;
    [[nodiscard]] bool isSolved() const;

    // 绘制棋盘、玩家、箱子和状态面板。
    void render();
    void drawBoard();
    void drawCrate(Position position);
    void drawPlayer();
    void drawText(const sf::String& value, unsigned int size,
                  sf::Vector2f position, sf::Color color);
    [[nodiscard]] sf::Vector2f tilePosition(Position position) const;
    [[nodiscard]] std::string elapsedTimeText() const;

    // SFML 窗口与字体资源。
    sf::RenderWindow window_;
    sf::Font font_;

    // 当前地图、目标点、箱子、玩家位置和可撤销历史。
    std::vector<MapRows> mapLibrary_;
    MapRows currentMap_;
    MapRows walls_;
    std::vector<Position> goals_;
    std::vector<Position> crates_;
    std::vector<Snapshot> history_;
    Position player_{};
    Position facing_{0, 1};
    std::mt19937 randomEngine_;

    // 计时、成绩统计和关卡状态。
    sf::Clock gameClock_;
    float completionTime_{};
    float bestTime_{};
    int moveCount_{};
    int pushCount_{};
    int pullCount_{};
    bool won_{};
};
