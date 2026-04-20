#pragma once
#include "Tile.h"
#include <vector>
using namespace std;

class Board {
public:
    int cols;
    int rows;
    int mineCount;
    vector<vector<Tile>> tiles;

    Board(int cols, int rows, int mineCount);
    void generate();
    bool reveal(int col, int row);    // returns true if a mine was clicked
    bool checkVictory();
    void flagAllMines(int &flagCount);
    void revealAllMines();

private:
    bool inBounds(int col, int row);
    int countAdjacentMines(int col, int row);
    void floodReveal(int col, int row);
};
