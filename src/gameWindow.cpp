#include "gameWindow.h"
#include <iostream>
using namespace std;

gameWindow::gameWindow(string playerName, int cols, int rows, int mineCount)
    : board(cols, rows, mineCount) {

    this->playerName = playerName;
    this->cols = cols;
    this->rows = rows;
    this->mineCount = mineCount;
    this->state = GameState::Playing;
    this->debugMode = false;
    this->paused = false;
    this->leaderboardOpen = false;
    this->flagCount = 0;
    this->hasNewRecord = false;
    this->accumulatedTime = sf::Time::Zero;

    loadTextures();

    // Calculate where each button lives (top-left corner)
    float btnY = 32.0f * (rows + 0.5f);
    posFace = sf::Vector2f((cols / 2.0f) * 32.0f - 32.0f, btnY);
    posDebug = sf::Vector2f(cols * 32.0f - 304.0f, btnY);
    posPause = sf::Vector2f(cols * 32.0f - 240.0f, btnY);
    posLeaderboard = sf::Vector2f(cols * 32.0f - 176.0f, btnY);
}

void gameWindow::loadTextures() {
    texTileHidden.loadFromFile("../files/images/tile_hidden.png");
    texTileRevealed.loadFromFile("../files/images/tile_revealed.png");
    texMine.loadFromFile("../files/images/mine.png");
    texFlag.loadFromFile("../files/images/flag.png");

    for (int i = 0; i < 8; i++)
        texNumbers[i].loadFromFile("../files/images/number_" + to_string(i + 1) + ".png");

    texDigits.loadFromFile("../files/images/digits.png");
    texFaceHappy.loadFromFile("../files/images/face_happy.png");
    texFaceWin.loadFromFile("../files/images/face_win.png");
    texFaceLose.loadFromFile("../files/images/face_lose.png");
    texDebug.loadFromFile("../files/images/debug.png");
    texPause.loadFromFile("../files/images/pause.png");
    texPlay.loadFromFile("../files/images/play.png");
    texLeaderboard.loadFromFile("../files/images/leaderboard.png");
}

// Returns total seconds elapsed (capped at 999)
int gameWindow::getElapsedSeconds() {
    sf::Time total = accumulatedTime;
    if (state == GameState::Playing && !paused && !leaderboardOpen)
        total += gameClock.getElapsedTime();

    int secs = (int)total.asSeconds();
    if (secs > 999) {
        secs = 999;
    }
    return secs;
}

// Draw a single sprite button at a given position
void gameWindow::drawButton(sf::RenderWindow &window, sf::Texture &tex, sf::Vector2f pos) {
    sf::Sprite spr(tex);
    spr.setPosition(pos);
    window.draw(spr);
}

// Draw one digit from digits.png (0-9, or 10 for the minus sign)
void gameWindow::drawDigit(sf::RenderWindow &window, int digit, float x, float y) {
    sf::Sprite spr(texDigits);
    spr.setTextureRect(sf::IntRect({digit * 21, 0}, {21, 32}));
    spr.setPosition({x, y});
    window.draw(spr);
}

void gameWindow::drawMineCounter(sf::RenderWindow &window) {
    int count = mineCount - flagCount;
    float y = 32.0f * (rows + 0.5f) + 16.0f;

    if (count < 0) {
        drawDigit(window, 10, 12.0f, y);  // draw '-'
        count = -count;
    }
    if (count > 999) {
        count = 999;
    }

    drawDigit(window, count / 100,33.0f, y);
    drawDigit(window, (count % 100) / 10,54.0f, y);
    drawDigit(window, count % 10,75.0f, y);
}

void gameWindow::drawTimer(sf::RenderWindow &window) {
    int total = getElapsedSeconds();
    int mins = total / 60;
    int secs = total % 60;
    if (mins > 99) mins = 99;

    float y = 32.0f * (rows + 0.5f) + 16.0f;
    float mX = cols * 32.0f - 97.0f;
    float sX = cols * 32.0f - 54.0f;

    drawDigit(window,mins / 10, mX, y);
    drawDigit(window,mins % 10, mX + 21.0f, y);
    drawDigit(window,secs / 10, sX, y);
    drawDigit(window,secs % 10, sX + 21.0f, y);
}

void gameWindow::drawTile(sf::RenderWindow &window, int col, int row) {
    Tile t = board.tiles[row][col];
    float x = col * 32.0f;
    float y = row * 32.0f;

    // When paused or leaderboard is open, all tiles show as revealed (blank)
    if (paused || leaderboardOpen) {
        sf::Sprite base(texTileRevealed);
        base.setPosition({x, y});
        window.draw(base);
        return;
    }

    // On defeat, show all mines
    if (state == GameState::Lost && t.hasMine) {
        sf::Sprite base(texTileRevealed);
        base.setPosition({x, y});
        window.draw(base);
        sf::Sprite mine(texMine);
        mine.setPosition({x, y});
        window.draw(mine);
        return;
    }

    if (t.state == TileState::Revealed) {
        sf::Sprite base(texTileRevealed);
        base.setPosition({x, y});
        window.draw(base);

        if (!t.hasMine && t.adjacentMines > 0) {
            sf::Sprite num(texNumbers[t.adjacentMines - 1]);
            num.setPosition({x, y});
            window.draw(num);
        }

    } else if (t.state == TileState::Flagged) {
        sf::Sprite base(texTileHidden);
        base.setPosition({x, y});
        window.draw(base);
        sf::Sprite flag(texFlag);
        flag.setPosition({x, y});
        window.draw(flag);

    } else {
        // Hidden tile
        sf::Sprite base(texTileHidden);
        base.setPosition({x, y});
        window.draw(base);

        // In debug mode, show mines on hidden tiles
        if (debugMode && t.hasMine) {
            sf::Sprite mine(texMine);
            mine.setPosition({x, y});
            window.draw(mine);
        }
    }
}

void gameWindow::draw(sf::RenderWindow &window) {
    window.clear(sf::Color::White);

    // Draw all tiles
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            drawTile(window, c, r);

    // Draw face button (changes based on game state)
    if (state == GameState::Won)
        drawButton(window, texFaceWin, posFace);
    else if (state == GameState::Lost)
        drawButton(window, texFaceLose, posFace);
    else
        drawButton(window, texFaceHappy, posFace);

    drawButton(window, texDebug, posDebug);

    // Show play icon when paused, pause icon when playing
    if (paused)
        drawButton(window, texPlay, posPause);
    else
        drawButton(window, texPause, posPause);

    drawButton(window, texLeaderboard, posLeaderboard);

    drawMineCounter(window);
    drawTimer(window);

    window.display();
}

bool gameWindow::isButtonHit(sf::Vector2f pos, float mx, float my) {
    return mx >= pos.x && mx < pos.x + 64.0f &&
           my >= pos.y && my < pos.y + 64.0f;
}

void gameWindow::handleLeftClick(float mx, float my) {
    // Only tile clicks reach here (buttons handled in run())
    if (my >= rows * 32.0f) return;
    if (paused || state != GameState::Playing) return;

    int col = (int)(mx / 32);
    int row = (int)(my / 32);

    if (col < 0 || col >= cols || row < 0 || row >= rows) return;
    if (board.tiles[row][col].state == TileState::Flagged) return;

    bool hitMine = board.reveal(col, row);
    if (hitMine)
        triggerDefeat();
    else
        checkVictory();
}

void gameWindow::handleRightClick(float mx, float my) {
    if (paused || state != GameState::Playing || leaderboardOpen) {
        return;
    }
    if (my >= rows * 32.0f) {
        return;
    }

    int col = (int)(mx / 32);
    int row = (int)(my / 32);

    if (col < 0 || col >= cols || row < 0 || row >= rows) {
        return;
    }

    Tile &t = board.tiles[row][col];
    if (t.state == TileState::Hidden) {
        t.state = TileState::Flagged;
        flagCount++;
    } else if (t.state == TileState::Flagged) {
        t.state = TileState::Hidden;
        flagCount--;
    }
}

void gameWindow::checkVictory() {
    if (!board.checkVictory()) return;

    state = GameState::Won;
    accumulatedTime += gameClock.getElapsedTime();  // freeze the timer

    board.flagAllMines(flagCount);  // auto-flag remaining mines

    int totalSecs = (int)accumulatedTime.asSeconds();
    hasNewRecord = leaderboard.checkAndInsert(playerName, totalSecs);
}

void gameWindow::triggerDefeat() {
    state = GameState::Lost;
    accumulatedTime += gameClock.getElapsedTime();  // freeze the timer
}

void gameWindow::resetGame() {
    board.generate();
    state = GameState::Playing;
    debugMode = false;
    paused = false;
    leaderboardOpen = false;
    flagCount = 0;
    hasNewRecord = false;
    accumulatedTime = sf::Time::Zero;
    gameClock.restart();
}

void gameWindow::openLeaderboard(sf::RenderWindow &window) {
    bool wasPaused = paused;

    // Stop the timer while the leaderboard is open
    if (state == GameState::Playing && !paused)
        accumulatedTime += gameClock.getElapsedTime();

    leaderboardOpen = true;
    draw(window);  // render tiles as revealed before leaderboard blocks

    // Use the already-updated entries if a new record was just set,
    // otherwise re-read the file for fresh data
    if (!hasNewRecord)
        leaderboard.readFromFile();

    leaderboard.show(cols * 32, rows * 32 + 100);

    leaderboardOpen = false;

    // Resume timer only if game was not paused before
    if (state == GameState::Playing && !wasPaused)
        gameClock.restart();
}

void gameWindow::run() {
    sf::RenderWindow window(
        sf::VideoMode({(unsigned int)(cols * 32), (unsigned int)(rows * 32 + 100)}),
        "Minesweeper",
        sf::Style::Close
    );

    gameClock.restart();

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }

            if (const auto *mb = event->getIf<sf::Event::MouseButtonPressed>()) {
                float mx = (float)mb->position.x;
                float my = (float)mb->position.y;

                if (mb->button == sf::Mouse::Button::Left) {

                    // Face button always resets the game
                    if (isButtonHit(posFace, mx, my)) {
                        resetGame();
                        continue;
                    }

                    // Leaderboard button always works
                    if (isButtonHit(posLeaderboard, mx, my)) {
                        openLeaderboard(window);
                        continue;
                    }

                    // Pause/play only works during active gameplay
                    if (isButtonHit(posPause, mx, my) && state == GameState::Playing) {
                        if (!paused) {
                            paused = true;
                            accumulatedTime += gameClock.restart();
                        } else {
                            paused = false;
                            gameClock.restart();
                        }
                        continue;
                    }

                    // Debug only works when game is active and not paused
                    if (isButtonHit(posDebug, mx, my) &&
                        state == GameState::Playing && !paused) {
                        debugMode = !debugMode;
                        continue;
                    }

                    handleLeftClick(mx, my);

                } else if (mb->button == sf::Mouse::Button::Right) {
                    handleRightClick(mx, my);
                }
            }
        }

        draw(window);
    }
}
