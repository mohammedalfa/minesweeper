#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>

class Tile {
private:
    bool flag = false;
    bool mine = false;
    bool revealed = false;
    int adjacentMines = 0;
    Tile* neighbors[8] = {nullptr};

public:
    void setMine() {
        mine = true;
    }

    bool isMine() const {
        return mine;
    }

    void toggleFlag() {
        if (!revealed) flag = !flag;
    }

    bool isFlagged() const {
        return flag;
    }

    void reveal() {
        if (!flag) revealed = true;
    }

    bool isRevealed() const {
        return revealed;
    }

    void setAdjacentMines(int count) {
        adjacentMines = count;
    }

    int getAdjacentMines() const {
        return adjacentMines;
    }

    void setNeighbor(int index, Tile* tile) {
        neighbors[index] = tile;
    }

    Tile* getNeighbor(int index) const {
        return neighbors[index];
    }

    Tile** getAllNeighbors() {
        return neighbors;
    }
};

class Board {
private:
    int rowCount;
    int colCount;
    Tile* board;

    int index(int row, int col) const {
        return row * colCount + col;
    }

    bool inBounds(int row, int col) const {
        return row >= 0 && row < rowCount && col >= 0 && col < colCount;
    }

public:
    Board(int row, int col) : rowCount(row), colCount(col) {
        board = new Tile[row * col];
    }

    ~Board() {
        delete[] board;
    }

    int getRowCount() const {
        return rowCount;
    }

    int getColCount() const {
        return colCount;
    }

    int getTileCount() const {
        return rowCount * colCount;
    }

    Tile* getBoard() const {
        return board;
    }

    Tile* getTile(int row, int col) {
        if (inBounds(row, col))
            return &board[index(row, col)];
        return nullptr;
    }

    void setupNeighbors() {
        const int dir[8][2] = {{-1,-1},{-1,0},{-1,1},
                               { 0,-1},        { 0,1},
                               { 1,-1},{ 1,0},{ 1,1}};
        for (int i = 0; i < rowCount; ++i) {
            for (int j = 0; j < colCount; ++j) {
                Tile* current = getTile(i, j);
                for (int d = 0; d < 8; ++d) {
                    int ni = i + dir[d][0];
                    int nj = j + dir[d][1];
                    if (inBounds(ni, nj)) {
                        current->setNeighbor(d, getTile(ni, nj));
                    }
                }
            }
        }
    }

    void placeMines(int count) {
        srand(time(0));
        int placed = 0;
        while (placed < count) {
            int r = rand() % rowCount;
            int c = rand() % colCount;
            Tile* tile = getTile(r, c);
            if (!tile->isMine()) {
                tile->setMine();
                ++placed;
            }
        }
    }

    void calculateAdjacentMines() {
        for (int i = 0; i < rowCount; ++i) {
            for (int j = 0; j < colCount; ++j) {
                Tile* tile = getTile(i, j);
                int count = 0;
                for (int n = 0; n < 8; ++n) {
                    Tile* neighbor = tile->getNeighbor(n);
                    if (neighbor && neighbor->isMine())
                        ++count;
                }
                tile->setAdjacentMines(count);
            }
        }
    }

    void reset(int mineCount) {
        delete board;
        board = new Tile[rowCount * colCount];
        placeMines(mineCount);
        setupNeighbors();
        calculateAdjacentMines();
    }
};
