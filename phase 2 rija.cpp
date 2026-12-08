#include <iostream>
# include <iomanip>
using namespace std;
#include "minesweeper.h"


struct Cell
{
    bool has_mine;
    bool is_revealed;
    bool is_flagged;
    int adj_mines;
};

struct Game
{
    Cell *board;

    int rows;
    int cols;
    int total_mines;
    int flags_placed;
    int moves;

    bool first_move;
    bool game_over;
    bool won;
};
void flood_fill() {
    if
}