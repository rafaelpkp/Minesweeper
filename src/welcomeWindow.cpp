#include "welcomeWindow.h"
#include <cctype>
using namespace std;

void welcomeWindow::centerText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(
        textRect.position.x + textRect.size.x / 2.0f,
        textRect.position.y + textRect.size.y / 2.0f
    ));
    text.setPosition(sf::Vector2f(x, y));
}

welcomeWindow::welcomeWindow(int width, int height)
    : titleText(font), promptText(font), nameText(font) {

    this->width = width;
    this->height = height;
    this->closedByUser = false;
    this->playerName = "";

    font.openFromFile("../files/font.ttf");

    titleText.setString("WELCOME TO MINESWEEPER!");
    titleText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    titleText.setFillColor(sf::Color::White);
    titleText.setCharacterSize(24);
    centerText(titleText, width / 2.0f, height / 2.0f - 150);

    promptText.setString("Enter your name:");
    promptText.setStyle(sf::Text::Bold);
    promptText.setFillColor(sf::Color::White);
    promptText.setCharacterSize(20);
    centerText(promptText, width / 2.0f, height / 2.0f - 75);

    nameText.setString("|");
    nameText.setStyle(sf::Text::Bold);
    nameText.setFillColor(sf::Color::Yellow);
    nameText.setCharacterSize(18);
    centerText(nameText, width / 2.0f, height / 2.0f - 45);
}

void welcomeWindow::handleInput(sf::Event::TextEntered textEntered) {
    unsigned int code = textEntered.unicode;

    if (code == 8) {
        // Backspace: remove last character
        if (!playerName.empty())
            playerName.pop_back();

    } else if (code == 13) {
        // Enter: close window if name is not empty
        if (!playerName.empty())
            closedByUser = true;

    } else if (playerName.size() < 10 && isalpha((int)code)) {
        // Only accept letters; capitalize first, lowercase the rest
        char ch = (char)code;
        if (playerName.empty())
            playerName += (char)toupper(ch);
        else
            playerName += (char)tolower(ch);
    }

    // Update the displayed name with the cursor
    nameText.setString(playerName + "|");
    centerText(nameText, width / 2.0f, height / 2.0f - 45);
}

void welcomeWindow::draw(sf::RenderWindow &window) {
    window.draw(titleText);
    window.draw(promptText);
    window.draw(nameText);
}

string welcomeWindow::getName() {
    return playerName;
}

bool welcomeWindow::wasClosed() {
    return closedByUser;
}
