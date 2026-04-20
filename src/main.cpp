#include <SFML/Graphics.hpp>
#include "welcomeWindow.h"
#include "gameWindow.h"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;

int main() {
    // Read board settings from config file
    ifstream configFile("../files/config.cfg");
    if (!configFile.is_open()) {
        cout << "Error: could not open ../files/config.cfg" << endl;
        return 1;
    }

    int cols, rows, mineCount;
    configFile >> cols >> rows >> mineCount;
    configFile.close();

    cout << "Config loaded: " << cols << "x" << rows << " with " << mineCount << " mines" << endl;

    int winWidth  = cols * 32;
    int winHeight = rows * 32 + 100;

    string playerName = "";
    bool launchGame = false;

    // --- Welcome window scope ---
    {
        sf::RenderWindow welcomeWin(
            sf::VideoMode({(unsigned int)winWidth, (unsigned int)winHeight}),
            "Minesweeper",
            sf::Style::Close
        );

        welcomeWindow welcome(winWidth, winHeight);

        while (welcomeWin.isOpen()) {
            while (auto event = welcomeWin.pollEvent()) {
                if (event->is<sf::Event::Closed>())
                    return 0;  // X button: quit the whole program

                if (const auto *te = event->getIf<sf::Event::TextEntered>())
                    welcome.handleInput(*te);

                if (const auto *ke = event->getIf<sf::Event::KeyPressed>()) {
                    if (ke->code == sf::Keyboard::Key::Enter && !welcome.getName().empty()) {
                        playerName = welcome.getName();
                        launchGame = true;
                        welcomeWin.close();
                    }
                }
            }

            // Player pressed Enter with a valid name
            if (welcome.wasClosed()) {
                playerName = welcome.getName();
                launchGame = true;
                welcomeWin.close();
                break;
            }

            welcomeWin.clear(sf::Color::Blue);
            welcome.draw(welcomeWin);
            welcomeWin.display();
        }
    }  // welcome window is destroyed here

    if (!launchGame) {
        cout << "Welcome closed without launching game." << endl;
        return 0;
    }

    cout << "Launching game window for player: " << playerName << endl;

    // --- Game window ---
    gameWindow game(playerName, cols, rows, mineCount);
    cout << "gameWindow constructed, running..." << endl;
    game.run();
    cout << "Game ended." << endl;

    return 0;
}
