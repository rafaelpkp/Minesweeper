#include "Board.h"
#include <queue>
using namespace std;

Board::Board(int cols, int rows, int mineCount) {
    this->cols = cols;
    this->rows = rows;
    this->mineCount = mineCount;

    // Build the 2D grid of tiles
    tiles.resize(rows);
    for (int r = 0; r < rows; r++) {
        tiles[r].resize(cols);
        for (int c = 0; c < cols; c++) {
            tiles[r][c].col = c;
            tiles[r][c].row = r;
        }
    }

    generate();
}

void Board::generate() {
    // Reset every tile back to its default state
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            tiles[r][c].hasMine = false;
            tiles[r][c].state = TileState::Hidden;
            tiles[r][c].adjacentMines = 0;
        }
    }

    // Put every position (0 to cols*rows-1) in a list, then shuffle it
    vector<int> positions;
    for (int i = 0; i < cols * rows; i++)
        positions.push_back(i);

    srand(time(0));
    for (int i = positions.size() - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = positions[i];
        positions[i] = positions[j];
        positions[j] = temp;
    }

    // The first mineCount positions in the shuffled list get mines
    for (int i = 0; i < mineCount; i++) {
        int r = positions[i] / cols;
        int c = positions[i] % cols;
        tiles[r][c].hasMine = true;
    }

    // Calculate how many mines border each tile
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            tiles[r][c].adjacentMines = countAdjacentMines(c, r);
}

bool Board::inBounds(int col, int row) {
    return col >= 0 && col < cols && row >= 0 && row < rows;
}

int Board::countAdjacentMines(int col, int row) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = row + dr;
            int nc = col + dc;
            if (inBounds(nc, nr) && tiles[nr][nc].hasMine)
                count++;
        }
    }
    return count;
}

bool Board::reveal(int col, int row) {
    if (!inBounds(col, row)) return false;

    Tile &t = tiles[row][col];
    if (t.state != TileState::Hidden) return false;

    if (t.hasMine) {
        t.state = TileState::Revealed;
        return true;  // player hit a mine
    }

    floodReveal(col, row);
    return false;
}

void Board::floodReveal(int col, int row) {
    // reveal tiles outward until we hit tiles with adjacent mines
    queue<pair<int, int>> q;
    q.push(make_pair(col, row));

    while (!q.empty()) {
        int c = q.front().first;
        int r = q.front().second;
        q.pop();

        if (!inBounds(c, r)) continue;

        Tile &t = tiles[r][c];
        if (t.state != TileState::Hidden) continue;
        if (t.hasMine) continue;

        t.state = TileState::Revealed;

        // Only spread to neighbors if this tile has zero adjacent mines
        if (t.adjacentMines == 0) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    q.push(make_pair(c + dc, r + dr));
                }
            }
        }
    }
}

bool Board::checkVictory() {
    // Win when every non-mine tile is revealed
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (!tiles[r][c].hasMine && tiles[r][c].state != TileState::Revealed)
                return false;
        }
    }
    return true;
}

void Board::flagAllMines(int &flagCount) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (tiles[r][c].hasMine && tiles[r][c].state != TileState::Flagged) {
                tiles[r][c].state = TileState::Flagged;
                flagCount++;
            }
        }
    }
}

void Board::revealAllMines() {
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (tiles[r][c].hasMine)
                tiles[r][c].state = TileState::Revealed;
}
