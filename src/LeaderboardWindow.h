#pragma once
#include <string>
#include <vector>
using namespace std;

struct LeaderboardEntry {
    int minutes;
    int seconds;
    string name;
    bool isNew;

    LeaderboardEntry() {
        minutes = 0;
        seconds = 0;
        isNew = false;
    }

    int totalSeconds() {
        return minutes * 60 + seconds;
    }

    // Returns time formatted as "MM:SS"
    string timeStr() {
        string m = to_string(minutes);
        string s = to_string(seconds);
        if (m.size() < 2) {
            m = "0" + m;
        }
        if (s.size() < 2) {
            s = "0" + s;
        }
        return m + ":" + s;
    }
};

class LeaderboardWindow {
public:
    vector<LeaderboardEntry> entries;

    void readFromFile();
    void writeToFile();
    bool checkAndInsert(string name, int totalSecs);
    void show(int gameWinWidth, int gameWinHeight);
};
