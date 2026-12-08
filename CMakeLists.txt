cmake_minimum_required(VERSION 3.20)
project(Minesweeper)

set(CMAKE_CXX_STANDARD 17)

add_executable(Minesweeper main.cpp board.cpp interface.cpp
        "phase 2 rija.cpp"
        "phase2 fiza.cpp")
