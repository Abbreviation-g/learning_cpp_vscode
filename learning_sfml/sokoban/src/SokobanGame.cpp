#include "SokobanGame.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <optional>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <utility>

#ifndef SOKOBAN_RESOURCES_DIR
#define SOKOBAN_RESOURCES_DIR "resources"
#endif

namespace
{
// 四个正交移动方向，同时用于玩家寻路和随机地图生成。
constexpr std::array<sf::Vector2i, 4> Directions{{
    {0, -1}, {0, 1}, {-1, 0}, {1, 0}
}};
}

// 加载字体和文本关卡，并初始化 SFML 窗口。
SokobanGame::SokobanGame()
    : window_(sf::VideoMode({WindowWidth, WindowHeight}), "Sokoban - SFML 3.0")
    , randomEngine_(std::random_device{}())
{
    const char* configuredFont = std::getenv("SOKOBAN_FONT_PATH");
    if (configuredFont != nullptr && configuredFont[0] != '\0')
    {
        if (!font_.openFromFile(configuredFont))
        {
            throw std::runtime_error(std::string("无法加载 SOKOBAN_FONT_PATH：") +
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
                "未找到系统字体，请将 SOKOBAN_FONT_PATH 设置为 .ttf 字体路径。");
        }
    }

    const auto resourcePath =
        std::filesystem::path(SOKOBAN_RESOURCES_DIR) / "maps.txt";
    mapLibrary_ = readMaps(resourcePath.string());
    if (mapLibrary_.empty())
    {
        throw std::runtime_error("地图资源文件中没有可用关卡。");
    }

    window_.setFramerateLimit(60);
    loadMap(mapLibrary_.front());
}

// 运行游戏事件循环；计时由 SFML 时钟独立推进。
void SokobanGame::run()
{
    while (window_.isOpen())
    {
        processEvents();
        render();
    }
}

// 读取由 --- 分隔的多张文本地图。
std::vector<SokobanGame::MapRows> SokobanGame::readMaps(const std::string& path)
{
    std::ifstream input(path);
    if (!input)
    {
        throw std::runtime_error("无法打开地图资源文件：" + path);
    }

    std::vector<MapRows> maps;
    MapRows currentRows;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line == "---" || line.empty())
        {
            if (!currentRows.empty())
            {
                maps.push_back(std::move(currentRows));
                currentRows.clear();
            }
            continue;
        }

        currentRows.push_back(line);
    }

    if (!currentRows.empty())
    {
        maps.push_back(std::move(currentRows));
    }

    return maps;
}

// 校验地图格式，并将地图字符拆分为墙、目标点、箱子和玩家状态。
void SokobanGame::loadMap(const MapRows& rows)
{
    if (rows.empty() || rows.front().empty())
    {
        throw std::runtime_error("地图不能为空。");
    }

    const std::size_t width = rows.front().size();
    for (const std::string& row : rows)
    {
        if (row.size() != width)
        {
            throw std::runtime_error("地图每一行必须具有相同宽度。");
        }
    }

    MapRows newWalls(rows.size(), std::string(width, ' '));
    std::vector<Position> newGoals;
    std::vector<Position> newCrates;
    Position newPlayer{};
    int playerCount = 0;

    for (std::size_t y = 0; y < rows.size(); ++y)
    {
        for (std::size_t x = 0; x < width; ++x)
        {
            const char tile = rows[y][x];
            const Position position{static_cast<int>(x), static_cast<int>(y)};
            switch (tile)
            {
                case '#':
                    newWalls[y][x] = '#';
                    break;
                case ' ':
                    break;
                case '.':
                    newGoals.push_back(position);
                    break;
                case '$':
                    newCrates.push_back(position);
                    break;
                case '*':
                    newGoals.push_back(position);
                    newCrates.push_back(position);
                    break;
                case '@':
                    newPlayer = position;
                    ++playerCount;
                    break;
                case '+':
                    newPlayer = position;
                    newGoals.push_back(position);
                    ++playerCount;
                    break;
                default:
                    throw std::runtime_error("地图包含未知字符。");
            }
        }
    }

    if (playerCount != 1 || newCrates.empty() || newCrates.size() != newGoals.size())
    {
        throw std::runtime_error("地图必须有一名玩家，且箱子数量必须与目标点一致。");
    }

    currentMap_ = rows;
    walls_ = std::move(newWalls);
    goals_ = std::move(newGoals);
    crates_ = std::move(newCrates);
    player_ = newPlayer;
    facing_ = {0, 1};
    history_.clear();
    moveCount_ = 0;
    pushCount_ = 0;
    pullCount_ = 0;
    completionTime_ = 0.F;
    won_ = false;
    gameClock_.restart();
    updateWinState();
}

// 在封闭空房间中随机摆放目标，并从完成状态反向生成可解局面。
void SokobanGame::createRandomMap()
{
    constexpr int width = 12;
    constexpr int height = 10;
    constexpr int crateCount = 3;

    walls_.assign(height, std::string(width, ' '));
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
            {
                walls_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = '#';
            }
        }
    }

    std::vector<Position> candidates;
    for (int y = 2; y < height - 2; ++y)
    {
        for (int x = 2; x < width - 2; ++x)
        {
            candidates.emplace_back(x, y);
        }
    }
    std::shuffle(candidates.begin(), candidates.end(), randomEngine_);

    goals_.assign(candidates.begin(), candidates.begin() + crateCount);
    crates_ = goals_;
    player_ = candidates[crateCount];

    // 从已完成的布局开始反向执行合法推箱步骤，保证生成的局面有解。
    struct ReversePush
    {
        std::size_t crateIndex;
        Position cratePosition;
        Position playerPosition;
    };

    for (int step = 0; step < 24; ++step)
    {
        std::vector<ReversePush> choices;
        for (std::size_t crateIndex = 0; crateIndex < crates_.size(); ++crateIndex)
        {
            for (const Position direction : Directions)
            {
                const Position newCrate = crates_[crateIndex] + direction;
                const Position newPlayer = crates_[crateIndex] + direction * 2;
                if (newCrate.x < 2 || newCrate.x >= width - 2 ||
                    newCrate.y < 2 || newCrate.y >= height - 2 ||
                    newPlayer.x < 2 || newPlayer.x >= width - 2 ||
                    newPlayer.y < 2 || newPlayer.y >= height - 2)
                {
                    continue;
                }

                if (!canWalk(newCrate, crates_) || !canWalk(newPlayer, crates_) ||
                    !canReach(player_, newCrate, crates_))
                {
                    continue;
                }

                choices.push_back({crateIndex, newCrate, newPlayer});
            }
        }

        if (choices.empty())
        {
            break;
        }

        std::uniform_int_distribution<std::size_t> choice(0, choices.size() - 1);
        const ReversePush& selected = choices[choice(randomEngine_)];
        crates_[selected.crateIndex] = selected.cratePosition;
        player_ = selected.playerPosition;
    }

    facing_ = {0, 1};
    history_.clear();
    moveCount_ = 0;
    pushCount_ = 0;
    pullCount_ = 0;
    completionTime_ = 0.F;
    won_ = false;
    currentMap_ = saveCurrentMap();
    gameClock_.restart();
    updateWinState();
}

// 将当前墙、目标、箱子和玩家状态序列化，供重开关卡使用。
SokobanGame::MapRows SokobanGame::saveCurrentMap() const
{
    MapRows rows = walls_;
    for (const Position goal : goals_)
    {
        rows[static_cast<std::size_t>(goal.y)][static_cast<std::size_t>(goal.x)] = '.';
    }
    for (const Position crate : crates_)
    {
        char& cell = rows[static_cast<std::size_t>(crate.y)][static_cast<std::size_t>(crate.x)];
        cell = isGoal(crate) ? '*' : '$';
    }

    char& playerCell =
        rows[static_cast<std::size_t>(player_.y)][static_cast<std::size_t>(player_.x)];
    playerCell = isGoal(player_) ? '+' : '@';
    return rows;
}

// 随机选择内置地图，或生成一个新的程序化关卡。
void SokobanGame::startRandomMap()
{
    std::uniform_int_distribution<int> choice(0, 3);
    const int selected = choice(randomEngine_);
    if (selected < 3 && mapLibrary_.size() > static_cast<std::size_t>(selected))
    {
        loadMap(mapLibrary_[static_cast<std::size_t>(selected)]);
        return;
    }

    createRandomMap();
}

// 恢复当前地图的初始布局并重置本局统计。
void SokobanGame::restartMap()
{
    loadMap(currentMap_);
}

// 从 SFML 窗口事件队列读取按键和关闭事件。
void SokobanGame::processEvents()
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

// 将方向键/WASD 映射为移动，并处理拉箱、撤销和关卡控制。
void SokobanGame::handleKeyPressed(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        window_.close();
        return;
    }
    if (key == sf::Keyboard::Key::N)
    {
        startRandomMap();
        return;
    }
    if (key == sf::Keyboard::Key::V)
    {
        restartMap();
        return;
    }
    if (key == sf::Keyboard::Key::R || key == sf::Keyboard::Key::Backspace)
    {
        undoMove();
        return;
    }
    if (won_)
    {
        return;
    }

    switch (key)
    {
        case sf::Keyboard::Key::Up:
        case sf::Keyboard::Key::W:
            static_cast<void>(movePlayer({0, -1}));
            break;
        case sf::Keyboard::Key::Down:
        case sf::Keyboard::Key::S:
            static_cast<void>(movePlayer({0, 1}));
            break;
        case sf::Keyboard::Key::Left:
        case sf::Keyboard::Key::A:
            static_cast<void>(movePlayer({-1, 0}));
            break;
        case sf::Keyboard::Key::Right:
        case sf::Keyboard::Key::D:
            static_cast<void>(movePlayer({1, 0}));
            break;
        case sf::Keyboard::Key::E:
            static_cast<void>(movePlayer(facing_, true));
            break;
        default:
            break;
    }
}

// 执行一步移动、推箱或拉箱；非法移动不会改变棋盘和计数。
bool SokobanGame::movePlayer(Position direction, bool pullCrate)
{
    const Position previousFacing = facing_;
    facing_ = direction;
    if (pullCrate)
    {
        const Position cratePosition = player_ - direction;
        const auto crate = std::find(crates_.begin(), crates_.end(), cratePosition);
        const Position destination = player_ + direction;
        if (crate == crates_.end() || !canWalk(destination, crates_))
        {
            return false;
        }

        rememberState(previousFacing);
        *crate = player_;
        player_ = destination;
        ++moveCount_;
        ++pullCount_;
        updateWinState();
        return true;
    }

    const Position destination = player_ + direction;
    if (isWall(destination))
    {
        return false;
    }

    auto crate = std::find(crates_.begin(), crates_.end(), destination);
    if (crate != crates_.end())
    {
        const Position beyondCrate = destination + direction;
        if (!canWalk(beyondCrate, crates_))
        {
            return false;
        }

        rememberState(previousFacing);
        *crate = beyondCrate;
        ++pushCount_;
    }
    else
    {
        rememberState(previousFacing);
    }

    player_ = destination;
    ++moveCount_;
    updateWinState();
    return true;
}

// 在合法操作发生前保存玩家、箱子、朝向和操作统计。
void SokobanGame::rememberState(Position previousFacing)
{
    history_.push_back({player_, crates_, previousFacing, moveCount_, pushCount_, pullCount_});
}

// 恢复最近一次保存的状态。
void SokobanGame::undoMove()
{
    if (history_.empty())
    {
        return;
    }

    const Snapshot previous = std::move(history_.back());
    history_.pop_back();
    player_ = previous.player;
    crates_ = previous.crates;
    facing_ = previous.facing;
    moveCount_ = previous.moves;
    pushCount_ = previous.pushes;
    pullCount_ = previous.pulls;
    won_ = false;
    completionTime_ = 0.F;
}

// 全部箱子进入目标点后锁定完成时间并更新本次运行中的最佳纪录。
void SokobanGame::updateWinState()
{
    if (won_ || !isSolved())
    {
        return;
    }

    won_ = true;
    completionTime_ = gameClock_.getElapsedTime().asSeconds();
    if (bestTime_ == 0.F || completionTime_ < bestTime_)
    {
        bestTime_ = completionTime_;
    }
}

// 越界位置和墙壁都视为不可通过。
bool SokobanGame::isWall(Position position) const
{
    return position.x < 0 || position.y < 0 ||
           position.y >= static_cast<int>(walls_.size()) ||
           position.x >= static_cast<int>(walls_.front().size()) ||
           walls_[static_cast<std::size_t>(position.y)]
                 [static_cast<std::size_t>(position.x)] == '#';
}

// 判断指定坐标当前是否存在箱子。
bool SokobanGame::hasCrate(Position position) const
{
    return std::find(crates_.begin(), crates_.end(), position) != crates_.end();
}

// 判断坐标是否为空地且没有箱子。
bool SokobanGame::canWalk(Position position, const std::vector<Position>& crates) const
{
    return !isWall(position) &&
           std::find(crates.begin(), crates.end(), position) == crates.end();
}

// 使用广度优先搜索判断玩家能否绕过墙和箱子到达目标格。
bool SokobanGame::canReach(Position start, Position target,
                           const std::vector<Position>& crates) const
{
    if (start == target)
    {
        return true;
    }

    std::vector<std::vector<bool>> visited(
        walls_.size(), std::vector<bool>(walls_.front().size(), false));
    std::queue<Position> pending;
    pending.push(start);
    visited[static_cast<std::size_t>(start.y)][static_cast<std::size_t>(start.x)] = true;

    while (!pending.empty())
    {
        const Position current = pending.front();
        pending.pop();
        for (const Position direction : Directions)
        {
            const Position next = current + direction;
            if (!canWalk(next, crates))
            {
                continue;
            }
            if (next == target)
            {
                return true;
            }

            const std::size_t nextY = static_cast<std::size_t>(next.y);
            const std::size_t nextX = static_cast<std::size_t>(next.x);
            if (!visited[nextY][nextX])
            {
                visited[nextY][nextX] = true;
                pending.push(next);
            }
        }
    }

    return false;
}

// 判断坐标是否为目标点。
bool SokobanGame::isGoal(Position position) const
{
    return std::find(goals_.begin(), goals_.end(), position) != goals_.end();
}

// 所有箱子都位于目标点时关卡完成。
bool SokobanGame::isSolved() const
{
    return !crates_.empty() &&
           std::all_of(crates_.begin(), crates_.end(),
                       [this](Position crate) { return isGoal(crate); });
}

// 绘制棋盘及侧边统计信息，并在胜利时显示完成提示。
void SokobanGame::render()
{
    window_.clear(sf::Color(14, 19, 29));
    drawBoard();

    drawText("SOKOBAN", 34, {730.F, 42.F}, sf::Color(127, 220, 187));
    drawText("PUSH EVERY CRATE TO A GOAL", 13, {732.F, 88.F},
             sf::Color(156, 169, 188));
    drawText("MOVES     " + std::to_string(moveCount_), 18, {732.F, 145.F},
             sf::Color(226, 232, 241));
    drawText("PUSHES    " + std::to_string(pushCount_), 18, {732.F, 180.F},
             sf::Color(226, 232, 241));
    drawText("PULLS       " + std::to_string(pullCount_), 18, {732.F, 215.F},
             sf::Color(226, 232, 241));

    const auto completed =
        std::count_if(crates_.begin(), crates_.end(),
                      [this](Position crate) { return isGoal(crate); });
    drawText("GOALS       " + std::to_string(completed) + " / " +
                 std::to_string(goals_.size()),
             18, {732.F, 250.F}, sf::Color(226, 232, 241));
    drawText("TIME          " + elapsedTimeText(), 18, {732.F, 285.F},
             sf::Color(226, 232, 241));
    if (bestTime_ > 0.F)
    {
        std::ostringstream best;
        best << std::fixed << std::setprecision(1) << bestTime_ << " s";
        drawText("BEST          " + best.str(), 18, {732.F, 320.F},
                 sf::Color(255, 207, 112));
    }

    drawText("ARROWS / WASD   Move", 15, {732.F, 405.F},
             sf::Color(180, 193, 210));
    drawText("E                         Pull", 15, {732.F, 435.F},
             sf::Color(180, 193, 210));
    drawText("R / BACKSPACE Undo", 15, {732.F, 465.F},
             sf::Color(180, 193, 210));
    drawText("V                         Restart", 15, {732.F, 495.F},
             sf::Color(180, 193, 210));
    drawText("N                         New map", 15, {732.F, 525.F},
             sf::Color(180, 193, 210));
    drawText("ESC                     Quit", 15, {732.F, 555.F},
             sf::Color(180, 193, 210));

    if (won_)
    {
        sf::RectangleShape overlay({static_cast<float>(WindowWidth),
                                    static_cast<float>(WindowHeight)});
        overlay.setFillColor(sf::Color(5, 9, 15, 195));
        window_.draw(overlay);
        drawText("LEVEL COMPLETE!", 38, {345.F, 315.F},
                 sf::Color(139, 240, 182));
        drawText("Press N for a new map or V to play again", 19,
                 {300.F, 370.F}, sf::Color(230, 235, 243));
    }

    window_.display();
}

// 先绘制墙壁、地板和目标点，再绘制箱子与玩家。
void SokobanGame::drawBoard()
{
    for (std::size_t y = 0; y < walls_.size(); ++y)
    {
        for (std::size_t x = 0; x < walls_[y].size(); ++x)
        {
            const Position tile{static_cast<int>(x), static_cast<int>(y)};
            const sf::Vector2f position = tilePosition(tile);
            sf::RectangleShape floor({TileSize - 2.F, TileSize - 2.F});
            floor.setPosition({position.x + 1.F, position.y + 1.F});

            if (isWall(tile))
            {
                floor.setFillColor(sf::Color(43, 58, 76));
                floor.setOutlineColor(sf::Color(61, 78, 99));
                floor.setOutlineThickness(1.F);
            }
            else
            {
                const bool alternate = (x + y) % 2 == 0;
                floor.setFillColor(alternate ? sf::Color(35, 46, 58)
                                             : sf::Color(39, 51, 63));
            }
            window_.draw(floor);

            if (isGoal(tile))
            {
                sf::CircleShape marker(9.F, 4);
                marker.setOrigin({9.F, 9.F});
                marker.setPosition({position.x + TileSize / 2.F,
                                    position.y + TileSize / 2.F});
                marker.setFillColor(sf::Color(242, 193, 91));
                window_.draw(marker);
            }
        }
    }

    for (const Position crate : crates_)
    {
        drawCrate(crate);
    }
    drawPlayer();
}

// 用程序绘制木箱，并用绿色区分已经到位的箱子。
void SokobanGame::drawCrate(Position position)
{
    const sf::Vector2f tile = tilePosition(position);
    sf::RectangleShape crate({TileSize - 14.F, TileSize - 14.F});
    crate.setPosition({tile.x + 7.F, tile.y + 7.F});
    crate.setFillColor(isGoal(position) ? sf::Color(93, 177, 123)
                                        : sf::Color(183, 119, 68));
    crate.setOutlineColor(sf::Color(31, 35, 42));
    crate.setOutlineThickness(3.F);
    window_.draw(crate);

    sf::RectangleShape verticalBrace({5.F, TileSize - 24.F});
    verticalBrace.setPosition({tile.x + TileSize / 2.F - 2.5F, tile.y + 12.F});
    verticalBrace.setFillColor(isGoal(position) ? sf::Color(54, 117, 78)
                                                : sf::Color(121, 72, 43));
    window_.draw(verticalBrace);

    sf::RectangleShape horizontalBrace({TileSize - 24.F, 5.F});
    horizontalBrace.setPosition({tile.x + 12.F, tile.y + TileSize / 2.F - 2.5F});
    horizontalBrace.setFillColor(isGoal(position) ? sf::Color(54, 117, 78)
                                                  : sf::Color(121, 72, 43));
    window_.draw(horizontalBrace);
}

// 用圆形和朝向标记绘制玩家，不依赖外部图片素材。
void SokobanGame::drawPlayer()
{
    const sf::Vector2f tile = tilePosition(player_);
    sf::CircleShape body(19.F);
    body.setPosition({tile.x + 8.F, tile.y + 12.F});
    body.setFillColor(sf::Color(90, 177, 226));
    body.setOutlineColor(sf::Color(28, 73, 101));
    body.setOutlineThickness(3.F);
    window_.draw(body);

    sf::CircleShape face(11.F);
    face.setPosition({tile.x + 16.F, tile.y + 5.F});
    face.setFillColor(sf::Color(240, 205, 165));
    window_.draw(face);

    sf::CircleShape facingMark(3.F);
    facingMark.setFillColor(sf::Color(32, 50, 67));
    facingMark.setPosition({tile.x + TileSize / 2.F + static_cast<float>(facing_.x) * 7.F - 3.F,
                            tile.y + TileSize / 2.F + static_cast<float>(facing_.y) * 7.F - 3.F});
    window_.draw(facingMark);
}

// 使用已加载字体绘制一段指定颜色的界面文字。
void SokobanGame::drawText(const sf::String& value, unsigned int size,
                           sf::Vector2f position, sf::Color color)
{
    sf::Text text(font_, value, size);
    text.setPosition(position);
    text.setFillColor(color);
    window_.draw(text);
}

// 将地图格坐标换算为窗口像素坐标。
sf::Vector2f SokobanGame::tilePosition(Position position) const
{
    return {BoardLeft + static_cast<float>(position.x) * TileSize,
            BoardTop + static_cast<float>(position.y) * TileSize};
}

// 返回当前用时或已完成关卡的固定耗时文本。
std::string SokobanGame::elapsedTimeText() const
{
    const float seconds = won_ ? completionTime_ : gameClock_.getElapsedTime().asSeconds();
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << seconds << " s";
    return output.str();
}
