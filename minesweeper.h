
#ifndef MINESWEEPER_H
#define MINESWEEPER_H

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

// r  functions (board.cpp)
void creategame(Game &game);
void place_mine(Game &game);
bool is_mine(const Game &game, int row, int col);
bool is_valid_position(const Game &game, int row, int col);
void calculate_numbers(Game &game);
void reveal_cell(Game &game, int row, int col);
void first_move_safety(Game &game, int row, int col);
void flood_fill(Game &game, int row, int col);
void check_win(Game &game);
void give_hint(const Game &game);

// f functions (interface.cpp)
void display_board(const Game &game, bool show_mines = false);
void display_status(const Game &game);
void flag_cell(Game &game, int row, int col);
bool load_test_layout(Game &game, const char *filename);
bool get_player_command(char &command, int &row, int &col);
void play_game(Game &game);

#endif

