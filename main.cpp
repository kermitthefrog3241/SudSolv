#include <iostream>
#include "Solver.h"

int main() {
    std::cout << "Welcome to SudSolv - Sudoku Solver!\n\n";

    // Example easy sudoku puzzle
    // 0 represents empty cells
//    std::string easyPuzzle =
//        "53..7....6..195....98....6.8...6.34..4.8.3..17...2...6.24......6..957.....8...36.9";
    std::string easyPuzzle =
            ".9.21....2..78..4.7.....23...25.7....3..9..7....8.25...79.....3.2..74..9....21.8.";

    // Example medium sudoku puzzle

    //std::string mediumPuzzle =
    //    "4.....8.5.3..........7......2.....6.....8.3.....5.2......1.5.9314.........2.7.8...";
    std::string mediumPuzzle =
        ".46..91..35..2..877.163..9.1....6.......1.......2....6.7..682.586..5..31..43..86.";

    std::cout << "Solving Easy Sudoku:\n";
    std::cout << "==================\n";
    try {
        Solver easySolver(easyPuzzle);
        if (easySolver.solveWithSteps()) {
            std::cout << "Easy puzzle solved successfully!\n";
        } else {
            std::cout << "Failed to solve easy puzzle.\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    std::cout << "\n\nSolving Medium Sudoku:\n";
    std::cout << "======================\n";
    try {
        Solver mediumSolver(mediumPuzzle);
        if (mediumSolver.solveWithSteps()) {
            std::cout << "Medium puzzle solved successfully!\n";
        } else {
            std::cout << "Failed to solve medium puzzle.\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    std::cout << "\n\nFinding All Solutions for Easy Sudoku:\n";
    std::cout << "=====================================\n";
    try {
        Solver allSolutionsSolver(easyPuzzle);
        std::cout << "Initial puzzle:\n";
        allSolutionsSolver.getBoard().print();
        std::cout << "\n";

        int solutionCount = allSolutionsSolver.findAllSolutions();
        std::cout << "Search complete!\n\n";
        allSolutionsSolver.printAllSolutions();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    return 0;
}


