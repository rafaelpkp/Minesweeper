#pragma once

// The three states a tile can be in
enum class TileState {
    Hidden,
    Flagged,
    Revealed
};

struct Tile {
    bool hasMine;
    TileState state;
    int adjacentMines;
    int col;
    int row;

    Tile() {
        hasMine = false;
        state = TileState::Hidden;
        adjacentMines = 0;
        col = 0;
        row = 0;
    }
};
