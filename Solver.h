#ifndef SUDSOLV_SOLVER_H
#define SUDSOLV_SOLVER_H

#include "Board.h"
#include <array>
#include <vector>
#include <cstdint>

class Solver {
private:
    Board board;
    std::array<std::array<uint16_t, 9>, 9> constraints;
    int stepCount;

    // Helper methods
    void initializeConstraints();
    void eliminateConstraint(int row, int col, int value);
    bool propagateConstraints();
    bool applyNakedSingles();
    bool applyHiddenSingles();
    std::pair<int, int> findMostConstrainedCell();
    std::vector<int> getPossibleValues(int row, int col) const;
    bool isValidPlacement(int row, int col, int value) const;

public:
    Solver(const Board& initialBoard);
    Solver(const std::string& puzzle);

    // Solving
    bool solve();
    bool solveWithSteps();

    // Getters
    Board getBoard() const;
    int getStepCount() const;

    // Reset
    void reset(const Board& newBoard);
    void reset(const std::string& puzzle);
};

#endif //SUDSOLV_SOLVER_H

