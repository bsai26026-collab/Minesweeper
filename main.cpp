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
void creategame(Game &game){
    cout << "entr number of rows (2-30): ";
    cin >> game.rows;
    cout << "enter number of columns (2-30): ";
    cin >> game.cols;
    while (game.rows < 2 || game.rows > 30
        || game.cols < 2 || game.cols > 30){
        cout<< "invalid! check grid dimention"<< endl;
        cout << "entr number of rows (2-30): ";
        cin >> game.rows;
        cout << "enter number of columns (2-30): ";
        cin >> game.cols;

    }
    cout << "enter number of mines: ";
    cin >> game.total_mines;
    while (game.total_mines < 1 ||
        game.total_mines >= game.rows * game.cols) {
        cout<< "invalid number " << endl;
        cout << "enter number of mines: ";
        cin >> game.total_mines;
    }
    game.board = new Cell[game.rows * game.cols];// dynamic memory alloc

    for (int i = 0; i < game.rows * game.cols; i++){
        game.board[i].has_mine = false;
        game.board[i].is_revealed = false;
        game.board[i].is_flagged = false;
        game.board[i].adj_mines = 0;
    }

    // initailize game info
    game.flags_placed = 0;
    game.moves = 0;
    game.first_move = true;
    game.game_over = false;
    game.won = false;

    cout << "board created" << endl;
}
void display_board(const Game &game){
    cout << "\n";

    for (int r = 0; r < game.rows; r++){
        for (int c = 0; c < game.cols; c++)
        {
            cout << "# ";
        }

        cout << endl;
    }
}
void place_mine(Game &game) {

    mt19937 generator(time(0)); // generator is variable

    uniform_int_distribution<int> randomrow(0,game.rows-1); // if 5 *5 then random wil be fro  0 - 4
    uniform_int_distribution<int> randomcol(0,game.cols-1);

    int placed = 0 ;
    while (placed < game.total_mines) {

        int row = randomrow(generator);
        int col = randomcol(generator);

        //2D SAI 1D
        int index = row * game.cols + col;

        if (game.board[index].has_mine == false) {

            game.board[index].has_mine = true;
            placed += 1;
        }
    }
}
bool is_mine(const Game &game, int row , int col) {

    int index = row * game.cols + col;
    return game.board[index].has_mine;
    // because ahs_mine is also bool
}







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
