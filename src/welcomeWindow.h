#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

class welcomeWindow {
public:
    welcomeWindow(int width, int height);
    void handleInput(sf::Event::TextEntered textEntered);
    void draw(sf::RenderWindow &window);
    string getName();
    bool wasClosed();

private:
    sf::Font font;
    string playerName;
    bool closedByUser;
    int width;
    int height;

    sf::Text titleText;
    sf::Text promptText;
    sf::Text nameText;

    void centerText(sf::Text &text, float x, float y);
};
