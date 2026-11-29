#include <iostream>
using namespace std;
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
void display_board(const Game &game)
{
    cout << "\n";
    for (int c = 0; c < game.cols; c++)          //for coloumns.
    {
            cout << c+1<<" ";
    }
    cout << endl;

    for (int r = 0; r < game.rows; r++)         //for rows
    {
        cout << r+1<<" ";
        for (int c = 0; c < game.cols; c++) {
            int index = r*game.cols + c;
            if (game.board[index].has_mine) {
                cout<<"* ";
            }
            else if (!game.board[index].is_revealed) {
                cout<<"# ";
            }
            else if (game.board[index].is_flagged) {
                cout<<"F ";
            }
            else {
                cout<<game.board[index].adj_mines<<" ";
            }
        }
        cout << endl;
    }

}