#include <iostream>
using namespace std;
#include <random>
#include <ctime>

// first make structs then
//get row and col user then make arr
//bBUT DELETE THE ARRAY fisrt write main and del the arr

struct Cell // aik cell
{
    bool has_mine;
    bool is_revealed;
    bool is_flagged;
    int adj_mines; //how many
};
struct Game // game puri
{
    Cell *board; // basicaaly for every cell on the board  'cell' had info and rember board is arr but use dma

    int rows;
    int cols;
    int total_mines;
    int flags_placed;
    int moves;

    bool first_move;
    bool game_over;
    bool won;
};
void creategame(Game &game);//rija
void place_mine(Game &game);//rija
bool is_mine(const Game &game, int row , int col);//rija
bool is_valid_position(const Game &game, int row,int col);//rija
void calculate_numbers(Game &game);//rija
void first_move_safety(Game &game, int row, int col);
void reveal_cell(Game &game, int row, int col);

//fiza
void display_board(const Game &game);
void display_status(const Game &game);
bool is_valid_position(const Game &game, int row , int col); // 2 same functions made
void flag_cell(Game &game, int row , int col);


// rember this
/* if (game.first_move)
{
    first_move_safety(game, row, col);
}

reveal_cell(game, row, col);*/


int main(){
    Game game;

    creategame(game);

    if (game.board != nullptr){   // Only display if memory allocate ho gi
        display_board(game);

        cout << "rows: " << game.rows<<endl;
        cout << "columns: " << game.cols<<endl;
        cout << "mines: " << game.total_mines<<endl;
        cout << "moves: " << game.moves << endl;

        // v imp delte memory allo
        delete[] game.board;
    }

    return 0;
}
