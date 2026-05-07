#include "Board.h"

Board::Board() {
    clear();
}

Board::Board(const std::string& puzzle) {
    loadFromString(puzzle);
}

int Board::getValue(int row, int col) const {
    return grid[row][col];
}

void Board::setValue(int row, int col, int value) {
    if (row >= 0 && row < 9 && col >= 0 && col < 9) {
        grid[row][col] = value;
    }
}

bool Board::isEmpty(int row, int col) const {
    return grid[row][col] == 0;
}

void Board::clear() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }
}

bool Board::isValid() const {
    // Check rows
    for (int row = 0; row < 9; row++) {
        std::array<bool, 10> seen = {};
        for (int col = 0; col < 9; col++) {
            int val = grid[row][col];
            if (val != 0) {
                if (seen[val]) return false;
                seen[val] = true;
            }
        }
    }

    // Check columns
    for (int col = 0; col < 9; col++) {
        std::array<bool, 10> seen = {};
        for (int row = 0; row < 9; row++) {
            int val = grid[row][col];
            if (val != 0) {
                if (seen[val]) return false;
                seen[val] = true;
            }
        }
    }

    // Check 3x3 boxes
    for (int boxRow = 0; boxRow < 3; boxRow++) {
        for (int boxCol = 0; boxCol < 3; boxCol++) {
            std::array<bool, 10> seen = {};
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    int row = boxRow * 3 + i;
                    int col = boxCol * 3 + j;
                    int val = grid[row][col];
                    if (val != 0) {
                        if (seen[val]) return false;
                        seen[val] = true;
                    }
                }
            }
        }
    }

    return true;
}

bool Board::isComplete() const {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (grid[row][col] == 0) {
                return false;
            }
        }
    }
    return isValid();
}

void Board::print() const {
    std::cout << "\n";
    for (int row = 0; row < 9; row++) {
        if (row % 3 == 0 && row != 0) {
            std::cout << "------+-------+------\n";
        }
        for (int col = 0; col < 9; col++) {
            if (col % 3 == 0 && col != 0) {
                std::cout << "| ";
            }
            int val = grid[row][col];
            if (val == 0) {
                std::cout << ". ";
            } else {
                std::cout << val << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void Board::loadFromString(const std::string& puzzle) {
    clear();
    std::cout << "puzz length is " << puzzle.length() << std::endl;
    if (puzzle.length() != 81) {
        throw std::invalid_argument("Puzzle must be exactly 81 characters");
    }

    for (int i = 0; i < 81; i++) {
        int row = i / 9;
        int col = i % 9;
        char digit = puzzle[i];

        if (digit >= '0' && digit <= '9') {
            grid[row][col] = digit - '0';
        } else if (digit == '.') {
            grid[row][col] = 0;
        } else {
            throw std::invalid_argument("Invalid character in puzzle string");
        }
    }
}

std::string Board::toString() const {
    std::string result;
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            result += (char)('0' + grid[row][col]);
        }
    }
    return result;
}

