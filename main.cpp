#include <iostream>
using namespace std;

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
    if (game.total_mines < 1 ||
        game.total_mines >= game.rows * game.cols){
        cout<< "invalid number " << endl;
        return;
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
