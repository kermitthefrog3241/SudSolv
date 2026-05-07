cmake_minimum_required(VERSION 3.30)
project(SudSolv)

set(CMAKE_CXX_STANDARD 20)

add_executable(SudSolv main.cpp Board.cpp Solver.cpp)
