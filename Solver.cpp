#include "Solver.h"
#include <algorithm>
#include <iostream>

Solver::Solver(const Board& initialBoard)
    : board(initialBoard), stepCount(0) {
    initializeConstraints();
}

Solver::Solver(const std::string& puzzle)
    : board(puzzle), stepCount(0) {
    initializeConstraints();
}

void Solver::initializeConstraints() {
    // Initialize all cells with all possible values (bits 1-9 set)
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board.isEmpty(row, col)) {
                constraints[row][col] = 0x3FE; // bits 1-9 set (0011111111110)
            } else {
                constraints[row][col] = 0;
            }
        }
    }

    // Remove constraints based on given values
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (!board.isEmpty(row, col)) {
                int value = board.getValue(row, col);
                eliminateConstraint(row, col, value);
            }
        }
    }
}

void Solver::eliminateConstraint(int row, int col, int value) {
    // Remove 'value' from all cells in the same row, column, and box
    // Eliminate from row
    for (int c = 0; c < 9; c++) {
        constraints[row][c] &= ~(1 << value);
    }

    // Eliminate from column
    for (int r = 0; r < 9; r++) {
        constraints[r][col] &= ~(1 << value);
    }

    // Eliminate from 3x3 box
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = boxRow; r < boxRow + 3; r++) {
        for (int c = boxCol; c < boxCol + 3; c++) {
            constraints[r][c] &= ~(1 << value);
        }
    }
}

std::vector<int> Solver::getPossibleValues(int row, int col) const {
    std::vector<int> possible;
    if (board.isEmpty(row, col)) {
        for (int val = 1; val <= 9; val++) {
            if (constraints[row][col] & (1 << val)) {
                possible.push_back(val);
            }
        }
    }
    return possible;
}

bool Solver::applyNakedSingles() {
    bool changed = false;
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board.isEmpty(row, col)) {
                auto possible = getPossibleValues(row, col);
                if (possible.size() == 1) {
                    int value = possible[0];
                    board.setValue(row, col, value);
                    eliminateConstraint(row, col, value);
                    changed = true;
                } else if (possible.empty()) {
                    return false; // Invalid state
                }
            }
        }
    }
    return true;
}

bool Solver::applyHiddenSingles() {
    bool changed = false;

    // Check rows
    for (int row = 0; row < 9; row++) {
        for (int val = 1; val <= 9; val++) {
            std::vector<int> positions;
            for (int col = 0; col < 9; col++) {
                if (board.isEmpty(row, col) && (constraints[row][col] & (1 << val))) {
                    positions.push_back(col);
                }
            }
            if (positions.size() == 1) {
                int col = positions[0];
                auto possible = getPossibleValues(row, col);
                if (possible.size() > 1) {
                    board.setValue(row, col, val);
                    eliminateConstraint(row, col, val);
                    changed = true;
                }
            } else if (positions.empty() && board.getValue(row, val % 9) == 0) {
                // Check if value is already in row
                bool found = false;
                for (int c = 0; c < 9; c++) {
                    if (board.getValue(row, c) == val) {
                        found = true;
                        break;
                    }
                }
                if (!found) return false; // Invalid state
            }
        }
    }

    return true;
}

bool Solver::propagateConstraints() {
    while (true) {
        bool changed = false;
        if (!applyNakedSingles()) return false;
        if (!applyHiddenSingles()) return false;

        // Check if anything changed
        bool hasEmpty = false;
        for (int row = 0; row < 9; row++) {
            for (int col = 0; col < 9; col++) {
                if (board.isEmpty(row, col)) {
                    hasEmpty = true;
                    break;
                }
            }
            if (hasEmpty) break;
        }

        if (!hasEmpty) break;
        if (!changed) break;
    }

    return true;
}

std::pair<int, int> Solver::findMostConstrainedCell() {
    int minConstraints = 10;
    int bestRow = -1, bestCol = -1;

    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board.isEmpty(row, col)) {
                auto possible = getPossibleValues(row, col);
                if (possible.size() < minConstraints) {
                    minConstraints = possible.size();
                    bestRow = row;
                    bestCol = col;
                }
            }
        }
    }

    return {bestRow, bestCol};
}

bool Solver::solve() {
    stepCount++;

    // Propagate constraints
    if (!propagateConstraints()) {
        return false;
    }

    // Check if solved
    if (board.isComplete()) {
        return true;
    }

    // Find most constrained cell
    auto [row, col] = findMostConstrainedCell();
    if (row == -1) {
        return false; // No empty cell found but not complete
    }

    auto possible = getPossibleValues(row, col);
    for (int value : possible) {
        // Save state
        Board savedBoard = board;
        auto savedConstraints = constraints;

        // Try this value
        board.setValue(row, col, value);
        eliminateConstraint(row, col, value);

        if (solve()) {
            return true;
        }

        // Restore state
        board = savedBoard;
        constraints = savedConstraints;
    }

    return false;
}

bool Solver::solveAll() {
    // Propagate constraints
    if (!propagateConstraints()) {
        return false;
    }

    // Check if solved
    if (board.isComplete()) {
        allSolutions.push_back(board);
        return true;
    }

    // Find most constrained cell
    auto [row, col] = findMostConstrainedCell();
    if (row == -1) {
        return false; // No empty cell found but not complete
    }

    bool foundSolution = false;
    auto possible = getPossibleValues(row, col);
    for (int value : possible) {
        // Save state
        Board savedBoard = board;
        auto savedConstraints = constraints;

        // Try this value
        board.setValue(row, col, value);
        eliminateConstraint(row, col, value);

        if (solveAll()) {
            foundSolution = true;
        }

        // Restore state
        board = savedBoard;
        constraints = savedConstraints;
    }

    return foundSolution;
}

bool Solver::solveWithSteps() {
    std::cout << "Initial puzzle:\n";
    board.print();

    if (solve()) {
        std::cout << "Solved in " << stepCount << " steps!\n";
        std::cout << "Solution:\n";
        board.print();
        return true;
    } else {
        std::cout << "No solution found.\n";
        return false;
    }
}

Board Solver::getBoard() const {
    return board;
}

int Solver::getStepCount() const {
    return stepCount;
}

void Solver::reset(const Board& newBoard) {
    board = newBoard;
    stepCount = 0;
    initializeConstraints();
}

void Solver::reset(const std::string& puzzle) {
    board = Board(puzzle);
    stepCount = 0;
    allSolutions.clear();
    initializeConstraints();
}

int Solver::findAllSolutions() {
    allSolutions.clear();
    stepCount = 0;
    solveAll();
    return allSolutions.size();
}

void Solver::printAllSolutions() const {
    if (allSolutions.empty()) {
        std::cout << "No solutions found.\n";
        return;
    }

    std::cout << "Found " << allSolutions.size() << " solution(s):\n";
    std::cout << "==============================\n\n";

    for (size_t i = 0; i < allSolutions.size(); i++) {
        std::cout << "Solution " << (i + 1) << ":\n";
        allSolutions[i].print();
        if (i < allSolutions.size() - 1) {
            std::cout << "\n";
        }
    }
}

std::vector<Board> Solver::getAllSolutions() const {
    return allSolutions;
}

int Solver::getSolutionCount() const {
    return allSolutions.size();
}


