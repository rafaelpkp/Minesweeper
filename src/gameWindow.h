#pragma once
#include "Board.h"
#include "LeaderboardWindow.h"
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

enum class GameState { Playing, Won, Lost };

class gameWindow {
public:
    gameWindow(string playerName, int cols, int rows, int mineCount);
    void run();

private:
    // Game data
    int cols;
    int rows;
    int mineCount;
    string playerName;
    GameState state;
    bool debugMode;
    bool paused;
    bool leaderboardOpen;
    int flagCount;
    bool hasNewRecord;

    // Timer
    sf::Clock gameClock;
    sf::Time accumulatedTime;

    // Board
    Board board;

    // Leaderboard
    LeaderboardWindow leaderboard;

    // Textures (never global - loaded inside constructor)
    sf::Texture texTileHidden;
    sf::Texture texTileRevealed;
    sf::Texture texMine;
    sf::Texture texFlag;
    sf::Texture texNumbers[8];
    sf::Texture texDigits;
    sf::Texture texFaceHappy;
    sf::Texture texFaceWin;
    sf::Texture texFaceLose;
    sf::Texture texDebug;
    sf::Texture texPause;
    sf::Texture texPlay;
    sf::Texture texLeaderboard;

    // Button positions (top-left corner of each 64x64 button)
    sf::Vector2f posFace;
    sf::Vector2f posDebug;
    sf::Vector2f posPause;
    sf::Vector2f posLeaderboard;

    // Private helper functions
    void loadTextures();
    void draw(sf::RenderWindow &window);
    void drawTile(sf::RenderWindow &window, int col, int row);
    void drawButton(sf::RenderWindow &window, sf::Texture &tex, sf::Vector2f pos);
    void drawDigit(sf::RenderWindow &window, int digit, float x, float y);
    void drawMineCounter(sf::RenderWindow &window);
    void drawTimer(sf::RenderWindow &window);

    bool isButtonHit(sf::Vector2f pos, float mx, float my);
    void handleLeftClick(float mx, float my);
    void handleRightClick(float mx, float my);

    int getElapsedSeconds();
    void checkVictory();
    void triggerDefeat();
    void resetGame();
    void openLeaderboard(sf::RenderWindow &window);
};
