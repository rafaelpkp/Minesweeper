#include "LeaderboardWindow.h"
#include <SFML/Graphics.hpp>
#include <fstream>
#include <sstream>
using namespace std;

void LeaderboardWindow::readFromFile() {
    entries.clear();
    ifstream file("../files/leaderboard.txt");
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        // Each line looks like: "07:01,Alex"
        int commaPos = line.find(',');
        if (commaPos == (int)string::npos) continue;

        string timeStr = line.substr(0, commaPos);
        string name = line.substr(commaPos + 1);

        LeaderboardEntry e;
        e.name = name;

        int colonPos = timeStr.find(':');
        if (colonPos != (int)string::npos) {
            e.minutes = stoi(timeStr.substr(0, colonPos));
            e.seconds = stoi(timeStr.substr(colonPos + 1));
        }
        entries.push_back(e);
    }
}

void LeaderboardWindow::writeToFile() {
    ofstream file("../files/leaderboard.txt");
    for (int i = 0; i < (int)entries.size(); i++)
        file << entries[i].timeStr() << "," << entries[i].name << "\n";
}

bool LeaderboardWindow::checkAndInsert(string name, int totalSecs) {
    readFromFile();

    // Clear any existing "new" markers
    for (int i = 0; i < (int)entries.size(); i++)
        entries[i].isNew = false;

    // Check if this time qualifies for the top 5
    bool qualifies = (int)entries.size() < 5;
    if (!qualifies) {
        for (int i = 0; i < (int)entries.size(); i++) {
            if (totalSecs < entries[i].totalSeconds()) {
                qualifies = true;
                break;
            }
        }
    }

    if (!qualifies) return false;

    // Build the new entry
    LeaderboardEntry newEntry;
    newEntry.name = name;
    newEntry.minutes = totalSecs / 60;
    newEntry.seconds = totalSecs % 60;
    newEntry.isNew = true;
    entries.push_back(newEntry);

    // Simple bubble sort by total seconds
    for (int i = 0; i < (int)entries.size(); i++) {
        for (int j = i + 1; j < (int)entries.size(); j++) {
            if (entries[j].totalSeconds() < entries[i].totalSeconds()) {
                LeaderboardEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }

    // Keep only top 5
    if ((int)entries.size() > 5)
        entries.resize(5);

    writeToFile();
    return true;
}

// Helper to center text (same as welcome window)
void setTextLB(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(
        textRect.position.x + textRect.size.x / 2.0f,
        textRect.position.y + textRect.size.y / 2.0f
    ));
    text.setPosition(sf::Vector2f(x, y));
}

void LeaderboardWindow::show(int gameWinWidth, int gameWinHeight) {
    int lbWidth  = gameWinWidth / 2;
    int lbHeight = gameWinHeight / 2;

    sf::RenderWindow lbWin(
        sf::VideoMode({(unsigned int)lbWidth, (unsigned int)lbHeight}),
        "Minesweeper",
        sf::Style::Close
    );

    sf::Font font;
    font.openFromFile("../files/font.ttf");

    // "LEADERBOARD" title
    sf::Text titleText(font);
    titleText.setString("LEADERBOARD");
    titleText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    titleText.setFillColor(sf::Color::White);
    titleText.setCharacterSize(20);
    setTextLB(titleText, lbWidth / 2.0f, lbHeight / 2.0f - 120);

    // Build the entries string: "1.\tMM:SS\tName\n\n2...."
    string content = "";
    for (int i = 0; i < (int)entries.size(); i++) {
        content += to_string(i + 1) + ".\t";
        content += entries[i].timeStr() + "\t";
        content += entries[i].name;
        if (entries[i].isNew)
            content += "*";
        if (i < (int)entries.size() - 1)
            content += "\n\n";
    }

    sf::Text contentText(font);
    contentText.setString(content);
    contentText.setStyle(sf::Text::Bold);
    contentText.setFillColor(sf::Color::White);
    contentText.setCharacterSize(18);
    setTextLB(contentText, lbWidth / 2.0f, lbHeight / 2.0f + 20);

    while (lbWin.isOpen()) {
        while (auto event = lbWin.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                lbWin.close();
        }

        lbWin.clear(sf::Color::Blue);
        lbWin.draw(titleText);
        lbWin.draw(contentText);
        lbWin.display();
    }
}
