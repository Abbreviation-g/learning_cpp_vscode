#pragma once

#include <SFML/Graphics.hpp>

#include <array>
#include <cstddef>
#include <random>
#include <vector>

class TetrisGame
{
public:
    // 创建游戏窗口、加载界面字体并初始化棋盘。
    TetrisGame();

    // 运行事件处理、状态更新和画面绘制组成的游戏循环。
    void run();

private:
    // 棋盘尺寸、格子大小以及棋盘在窗口中的绘制位置。
    static constexpr int BoardWidth = 10;
    static constexpr int BoardHeight = 20;
    static constexpr float CellSize = 30.F;
    static constexpr float BoardLeft = 36.F;
    static constexpr float BoardTop = 42.F;

    // 方块类型的枚举值与方块形状表、颜色表中的下标保持一致。
    enum class PieceType : std::size_t
    {
        I,
        O,
        T,
        J,
        L,
        S,
        Z
    };

    // 活动方块由类型、棋盘坐标和顺时针旋转次数组成。
    struct Piece
    {
        PieceType type{};
        sf::Vector2i position{};
        int rotation{};
    };

    // 棋盘格保存方块类型编号，-1 表示该格为空。
    using Board = std::array<std::array<int, BoardWidth>, BoardHeight>;
    // 每种方块由四个相对于自身原点的格子坐标表示。
    using PieceCells = std::array<sf::Vector2i, 4>;

    // 处理窗口事件并根据按键执行对应的游戏操作。
    void processEvents();
    void handleKeyPressed(sf::Keyboard::Key key);

    // 根据经过时间推进重力，并按当前状态绘制游戏画面。
    void update(sf::Time elapsed);
    void render();

    // 初始化新局、生成方块以及固定落地的方块。
    void reset();
    void spawnPiece();
    void lockPiece();

    // 处理旋转、下落、移动和碰撞检测等方块规则。
    void clearCompletedLines();
    void rotatePiece(int direction);
    void hardDrop();
    void softDrop();
    [[nodiscard]] bool movePiece(sf::Vector2i offset);
    [[nodiscard]] bool canPlace(const Piece& piece) const;
    [[nodiscard]] PieceType drawPieceType();
    [[nodiscard]] static PieceCells cellsFor(const Piece& piece);
    [[nodiscard]] static sf::Color colorFor(int type);
    [[nodiscard]] sf::Time gravityInterval() const;

    // 绘制棋盘、方块、文字和游戏状态提示。
    void drawBoard();
    void drawPiece(const Piece& piece, bool ghost = false);
    void drawBlock(sf::Vector2f position, int type, float size, bool ghost = false);
    void drawText(const sf::String& value, unsigned int size, sf::Vector2f position,
                  sf::Color color = sf::Color(225, 232, 245));

    // SFML 窗口和字体资源。
    sf::RenderWindow window_;
    sf::Font font_;

    // 当前棋盘、正在下落的方块和下一个方块。
    Board board_{};
    Piece currentPiece_{};
    PieceType nextPiece_{};
    std::vector<PieceType> pieceBag_;
    std::mt19937 randomEngine_;

    // 游戏进度和重力计时状态。
    sf::Time gravityAccumulator_{sf::Time::Zero};
    int score_{};
    int clearedLines_{};
    int level_{1};

    // 暂停和结束状态决定是否继续推进方块。
    bool paused_{};
    bool gameOver_{};
};
