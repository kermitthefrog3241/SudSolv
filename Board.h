#ifndef SUDSOLV_BOARD_H
#define SUDSOLV_BOARD_H

#include <array>
#include <iostream>
#include <string>

class Board {
private:
    std::array<std::array<int, 9>, 9> grid;

public:
    Board();
    explicit Board(const std::string& puzzle);

    // Getters and setters
    int getValue(int row, int col) const;
    void setValue(int row, int col, int value);
    bool isEmpty(int row, int col) const;

    // Board operations
    void clear();
    bool isValid() const;
    bool isComplete() const;

    // Display
    void print() const;

    // Load puzzle from string (0 = empty, 1-9 = digits)
    void loadFromString(const std::string& puzzle);

    // Get as string format
    std::string toString() const;
};

#endif //SUDSOLV_BOARD_H

