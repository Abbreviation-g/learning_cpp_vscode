#include "TetrisGame.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace
{
// 以 PieceType 的枚举顺序保存七种方块在 4x4 局部网格中的初始格子。
constexpr std::array<std::array<sf::Vector2i, 4>, 7> PieceShapes{{
    {{{0, 1}, {1, 1}, {2, 1}, {3, 1}}},
    {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},
    {{{1, 0}, {0, 1}, {1, 1}, {2, 1}}},
    {{{0, 0}, {0, 1}, {1, 1}, {2, 1}}},
    {{{2, 0}, {0, 1}, {1, 1}, {2, 1}}},
    {{{1, 0}, {2, 0}, {0, 1}, {1, 1}}},
    {{{0, 0}, {1, 0}, {1, 1}, {2, 1}}}
}};
}

// 加载用户指定或系统默认字体，创建窗口并开始一局新游戏。
TetrisGame::TetrisGame()
    : window_(sf::VideoMode({640, 690}), "Tetris - SFML 3.0")
    , randomEngine_(std::random_device{}())
{
    const char* configuredFont = std::getenv("TETRIS_FONT_PATH");
    if (configuredFont != nullptr && configuredFont[0] != '\0')
    {
        // 用户显式指定字体时，如果路径无效则报告错误，不静默回退。
        if (!font_.openFromFile(configuredFont))
        {
            throw std::runtime_error(std::string("Could not load TETRIS_FONT_PATH: ") +
                                     configuredFont);
        }
    }
    else
    {
#ifdef _WIN32
        constexpr std::array fontPaths{
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/segoeui.ttf"
        };
#else
        constexpr std::array fontPaths{
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf"
        };
#endif
        // 按平台尝试常见系统字体路径，避免把字体文件捆绑进项目。
        bool fontLoaded = false;
        for (const char* path : fontPaths)
        {
            if (font_.openFromFile(path))
            {
                fontLoaded = true;
                break;
            }
        }

        if (!fontLoaded)
        {
            throw std::runtime_error(
                "No system font was found. Set TETRIS_FONT_PATH to a .ttf font file.");
        }
    }

    // 限制绘制帧率，随后初始化棋盘、分数和首个方块。
    window_.setFramerateLimit(60);
    reset();
}

// 以固定顺序处理输入、推进游戏状态并绘制每一帧。
void TetrisGame::run()
{
    sf::Clock frameClock;
    while (window_.isOpen())
    {
        processEvents();
        update(frameClock.restart());
        render();
    }
}

// 读取窗口事件，并将键盘输入交给按键处理函数。
void TetrisGame::processEvents()
{
    while (const std::optional event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window_.close();
        }
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            handleKeyPressed(keyPressed->code);
        }
    }
}

// 根据按键执行移动、旋转、软降、硬降、暂停或重新开始。
void TetrisGame::handleKeyPressed(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        window_.close();
        return;
    }

    if (key == sf::Keyboard::Key::R)
    {
        reset();
        return;
    }

    if (key == sf::Keyboard::Key::P && !gameOver_)
    {
        paused_ = !paused_;
        gravityAccumulator_ = sf::Time::Zero;
        return;
    }

    if (paused_ || gameOver_)
    {
        return;
    }

    // 游戏暂停或结束时不再响应会改变当前方块位置的操作。
    switch (key)
    {
        case sf::Keyboard::Key::Left:
            static_cast<void>(movePiece({-1, 0}));
            break;
        case sf::Keyboard::Key::Right:
            static_cast<void>(movePiece({1, 0}));
            break;
        case sf::Keyboard::Key::Down:
            softDrop();
            break;
        case sf::Keyboard::Key::Z:
            rotatePiece(-1);
            break;
        case sf::Keyboard::Key::X:
        case sf::Keyboard::Key::Up:
            rotatePiece(1);
            break;
        case sf::Keyboard::Key::Space:
            hardDrop();
            break;
        default:
            break;
    }
}

// 使用累计时间控制重力，让方块按当前等级自动下落。
void TetrisGame::update(sf::Time elapsed)
{
    if (paused_ || gameOver_)
    {
        return;
    }

    gravityAccumulator_ += elapsed;
    const sf::Time interval = gravityInterval();
    while (gravityAccumulator_ >= interval)
    {
        gravityAccumulator_ -= interval;
        if (!movePiece({0, 1}))
        {
            // 方块无法继续下落时固定到棋盘，并等待下一帧处理新方块。
            lockPiece();
            gravityAccumulator_ = sf::Time::Zero;
            break;
        }
    }
}

// 绘制棋盘、落影、活动方块、分数面板和暂停/结束提示。
void TetrisGame::render()
{
    window_.clear(sf::Color(12, 16, 28));
    drawBoard();

    if (!gameOver_)
    {
        // 复制当前方块并向下试探，得到硬降落点作为落影位置。
        Piece ghost = currentPiece_;
        while (canPlace(Piece{ghost.type, {ghost.position.x, ghost.position.y + 1},
                              ghost.rotation}))
        {
            ++ghost.position.y;
        }
        drawPiece(ghost, true);
        drawPiece(currentPiece_);
    }

    drawText("TETRIS", 32, {370.F, 38.F}, sf::Color(100, 220, 255));
    drawText("NEXT", 15, {372.F, 106.F}, sf::Color(145, 160, 185));
    drawText("SCORE", 15, {372.F, 240.F}, sf::Color(145, 160, 185));
    drawText(std::to_string(score_), 25, {372.F, 262.F});
    drawText("LINES", 15, {372.F, 316.F}, sf::Color(145, 160, 185));
    drawText(std::to_string(clearedLines_), 23, {372.F, 338.F});
    drawText("LEVEL", 15, {490.F, 316.F}, sf::Color(145, 160, 185));
    drawText(std::to_string(level_), 23, {490.F, 338.F});
    drawText("ARROWS  Move / rotate", 14, {372.F, 415.F});
    drawText("Z / X     Rotate", 14, {372.F, 442.F});
    drawText("SPACE   Hard drop", 14, {372.F, 469.F});
    drawText("P             Pause", 14, {372.F, 496.F});
    drawText("R             Restart", 14, {372.F, 523.F});
    drawText("ESC         Quit", 14, {372.F, 550.F});

    const sf::Vector2f previewOrigin{395.F, 132.F};
    // 预览区使用更小的格子，展示即将出现的方块形状。
    const PieceCells previewCells = cellsFor(Piece{nextPiece_, {0, 0}, 0});
    for (const sf::Vector2i cell : previewCells)
    {
        drawBlock({previewOrigin.x + static_cast<float>(cell.x) * 22.F,
                   previewOrigin.y + static_cast<float>(cell.y) * 22.F},
                  static_cast<int>(nextPiece_), 22.F);
    }

    if (paused_ || gameOver_)
    {
        // 使用半透明遮罩突出当前状态，并提示继续或重新开始的按键。
        sf::RectangleShape overlay({640.F, 690.F});
        overlay.setFillColor(sf::Color(4, 7, 14, 190));
        window_.draw(overlay);
        drawText(gameOver_ ? "GAME OVER" : "PAUSED", 38, {195.F, 270.F},
                 sf::Color(255, 215, 120));
        drawText(gameOver_ ? "Press R to play again" : "Press P to resume", 18,
                 {205.F, 326.F});
    }

    window_.display();
}

// 清空棋盘并重置分数、等级、计时器和方块袋，开始新的一局。
void TetrisGame::reset()
{
    for (auto& row : board_)
    {
        row.fill(-1);
    }

    pieceBag_.clear();
    score_ = 0;
    clearedLines_ = 0;
    level_ = 1;
    paused_ = false;
    gameOver_ = false;
    gravityAccumulator_ = sf::Time::Zero;

    currentPiece_ = Piece{drawPieceType(), {3, 0}, 0};
    nextPiece_ = drawPieceType();
    // 初始位置发生碰撞时直接判定游戏结束。
    if (!canPlace(currentPiece_))
    {
        gameOver_ = true;
    }
}

// 将预览方块移入棋盘顶部，并检查生成位置是否被占用。
void TetrisGame::spawnPiece()
{
    currentPiece_ = Piece{nextPiece_, {3, 0}, 0};
    nextPiece_ = drawPieceType();
    if (!canPlace(currentPiece_))
    {
        gameOver_ = true;
    }
}

// 把活动方块写入棋盘，清除满行并生成下一个方块。
void TetrisGame::lockPiece()
{
    for (const sf::Vector2i cell : cellsFor(currentPiece_))
    {
        const int x = currentPiece_.position.x + cell.x;
        const int y = currentPiece_.position.y + cell.y;
        if (y >= 0 && y < BoardHeight && x >= 0 && x < BoardWidth)
        {
            board_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] =
                static_cast<int>(currentPiece_.type);
        }
    }

    clearCompletedLines();
    spawnPiece();
}

// 从底部向上查找满行，移除后下移上方行并更新分数和等级。
void TetrisGame::clearCompletedLines()
{
    int removedLines = 0;
    for (int row = BoardHeight - 1; row >= 0;)
    {
        const auto& cells = board_[static_cast<std::size_t>(row)];
        const bool full = std::all_of(cells.begin(), cells.end(), [](int cell) {
            return cell >= 0;
        });

        if (!full)
        {
            --row;
            continue;
        }

        // 消行后让上方行下落，并重新检查当前行以处理连续满行。
        for (int destination = row; destination > 0; --destination)
        {
            board_[static_cast<std::size_t>(destination)] =
                board_[static_cast<std::size_t>(destination - 1)];
        }
        board_[0].fill(-1);
        ++removedLines;
    }

    if (removedLines == 0)
    {
        return;
    }

    constexpr std::array<int, 5> LineScores{0, 100, 300, 500, 800};
    // 按一次清除的行数计分，并根据累计消行数提升等级。
    score_ += LineScores[static_cast<std::size_t>(removedLines)] * level_;
    clearedLines_ += removedLines;
    level_ = clearedLines_ / 10 + 1;
}

// 尝试旋转当前方块；若新方向无法放置，则依次尝试墙踢偏移。
void TetrisGame::rotatePiece(int direction)
{
    if (currentPiece_.type == PieceType::O)
    {
        return;
    }

    Piece rotated = currentPiece_;
    rotated.rotation = (rotated.rotation + direction + 4) % 4;

    // 简单墙踢：贴近边界旋转时尝试横移，减少无谓的旋转失败。
    constexpr std::array<sf::Vector2i, 6> wallKicks{{
        {0, 0}, {-1, 0}, {1, 0}, {-2, 0}, {2, 0}, {0, -1}
    }};
    for (const sf::Vector2i offset : wallKicks)
    {
        rotated.position = currentPiece_.position + offset;
        if (canPlace(rotated))
        {
            currentPiece_ = rotated;
            return;
        }
    }
}

// 将方块直接落到最底部，按下落距离加分后固定到棋盘。
void TetrisGame::hardDrop()
{
    int droppedRows = 0;
    while (movePiece({0, 1}))
    {
        ++droppedRows;
    }

    score_ += droppedRows * 2;
    lockPiece();
    gravityAccumulator_ = sf::Time::Zero;
}

// 向下移动一格并加分；如果下方被挡住，则立即固定方块。
void TetrisGame::softDrop()
{
    if (movePiece({0, 1}))
    {
        ++score_;
    }
    else
    {
        lockPiece();
    }
    gravityAccumulator_ = sf::Time::Zero;
}

// 在目标位置通过碰撞检测后才更新当前方块坐标。
bool TetrisGame::movePiece(sf::Vector2i offset)
{
    Piece moved = currentPiece_;
    moved.position += offset;
    if (!canPlace(moved))
    {
        return false;
    }

    currentPiece_ = moved;
    return true;
}

// 检查方块是否越界或与已经固定在棋盘上的方块重叠。
bool TetrisGame::canPlace(const Piece& piece) const
{
    for (const sf::Vector2i cell : cellsFor(piece))
    {
        const int x = piece.position.x + cell.x;
        const int y = piece.position.y + cell.y;
        if (x < 0 || x >= BoardWidth || y < 0 || y >= BoardHeight)
        {
            return false;
        }

        if (board_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] >= 0)
        {
            return false;
        }
    }

    return true;
}

// 从随机打乱的七方块袋中取出一个类型。
TetrisGame::PieceType TetrisGame::drawPieceType()
{
    if (pieceBag_.empty())
    {
        // 七种方块各入袋一次，再打乱顺序，避免随机数造成长时间缺少某种方块。
        pieceBag_ = {PieceType::I, PieceType::O, PieceType::T, PieceType::J,
                     PieceType::L, PieceType::S, PieceType::Z};
        std::shuffle(pieceBag_.begin(), pieceBag_.end(), randomEngine_);
    }

    const PieceType type = pieceBag_.back();
    pieceBag_.pop_back();
    return type;
}

// 根据方块的旋转次数，将局部格子坐标顺时针旋转并返回。
TetrisGame::PieceCells TetrisGame::cellsFor(const Piece& piece)
{
    PieceCells cells = PieceShapes[static_cast<std::size_t>(piece.type)];
    for (sf::Vector2i& cell : cells)
    {
        for (int turn = 0; turn < piece.rotation; ++turn)
        {
            // 在 4x4 网格中执行一次顺时针 90 度坐标变换。
            const int previousX = cell.x;
            cell.x = 3 - cell.y;
            cell.y = previousX;
        }
    }
    return cells;
}

// 根据方块类型编号返回对应的显示颜色。
sf::Color TetrisGame::colorFor(int type)
{
    constexpr std::array<sf::Color, 7> colors{{
        sf::Color(80, 220, 235),
        sf::Color(245, 210, 80),
        sf::Color(175, 105, 240),
        sf::Color(80, 125, 245),
        sf::Color(245, 150, 70),
        sf::Color(100, 210, 125),
        sf::Color(235, 90, 110)
    }};
    return colors[static_cast<std::size_t>(type)];
}

// 等级越高重力间隔越短，并设置最小间隔避免速度无限增加。
sf::Time TetrisGame::gravityInterval() const
{
    const float seconds = std::max(0.08F, 0.75F - static_cast<float>(level_ - 1) * 0.06F);
    return sf::seconds(seconds);
}

// 绘制棋盘背景、已固定方块和空格网格。
void TetrisGame::drawBoard()
{
    sf::RectangleShape boardBackground(
        {static_cast<float>(BoardWidth) * CellSize, static_cast<float>(BoardHeight) * CellSize});
    boardBackground.setPosition({BoardLeft, BoardTop});
    boardBackground.setFillColor(sf::Color(20, 26, 40));
    boardBackground.setOutlineColor(sf::Color(57, 70, 95));
    boardBackground.setOutlineThickness(2.F);
    window_.draw(boardBackground);

    for (int row = 0; row < BoardHeight; ++row)
    {
        for (int column = 0; column < BoardWidth; ++column)
        {
            const int type = board_[static_cast<std::size_t>(row)]
                                   [static_cast<std::size_t>(column)];
            if (type >= 0)
            {
                drawBlock({BoardLeft + static_cast<float>(column) * CellSize,
                           BoardTop + static_cast<float>(row) * CellSize},
                          type, CellSize);
            }
            else
            {
                sf::RectangleShape emptyCell({CellSize - 2.F, CellSize - 2.F});
                emptyCell.setPosition({BoardLeft + static_cast<float>(column) * CellSize + 1.F,
                                       BoardTop + static_cast<float>(row) * CellSize + 1.F});
                emptyCell.setFillColor(sf::Color(23, 30, 45));
                emptyCell.setOutlineColor(sf::Color(31, 39, 56));
                emptyCell.setOutlineThickness(1.F);
                window_.draw(emptyCell);
            }
        }
    }
}

// 按局部格子坐标绘制一个方块，可选择绘制为空心落影。
void TetrisGame::drawPiece(const Piece& piece, bool ghost)
{
    for (const sf::Vector2i cell : cellsFor(piece))
    {
        drawBlock({BoardLeft + static_cast<float>(piece.position.x + cell.x) * CellSize,
                   BoardTop + static_cast<float>(piece.position.y + cell.y) * CellSize},
                  static_cast<int>(piece.type), CellSize, ghost);
    }
}

// 绘制单个方块格子；落影使用透明填充和方块颜色描边。
void TetrisGame::drawBlock(sf::Vector2f position, int type, float size, bool ghost)
{
    sf::RectangleShape block({size - 3.F, size - 3.F});
    block.setPosition({position.x + 1.5F, position.y + 1.5F});
    block.setOutlineThickness(ghost ? 1.5F : 0.F);
    if (ghost)
    {
        block.setFillColor(sf::Color::Transparent);
        block.setOutlineColor(colorFor(type));
    }
    else
    {
        block.setFillColor(colorFor(type));
        block.setOutlineColor(sf::Color(255, 255, 255, 45));
    }
    window_.draw(block);
}

// 创建并绘制指定内容的界面文字。
void TetrisGame::drawText(const sf::String& value, unsigned int size, sf::Vector2f position,
                          sf::Color color)
{
    sf::Text text(font_, value, size);
    text.setPosition(position);
    text.setFillColor(color);
    window_.draw(text);
}
