#include <iostream>
#include <fstream>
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
void display_status(const Game &game) {
    cout<<"/n-----------------------"<<endl;
    cout<<"Mines left: "<<game.total_mines - game.flags_placed<<endl;
    cout<<"Moves: "<<game.moves<<endl;
    cout<<"-----------------------"<<endl;
}
bool is_valid_position(const Game &game, int row, int col) {
    //to check if it is within board.
    if (row >= 0 && row < game.rows && col >= 0 && col < game.cols) {
        return true;
    }
    else {
        return false;
    }
}
void flag_cell(Game &game, int row, int col) {
 //checking validation of the position
    if (!is_valid_position(game,row, col)) {
        cout<<"invalid position"<<endl;
        return;
    }
    int index = row * game.cols + col;
    if (game.board[index].is_revealed) {
        cout<<"This cell is already revealed"<<endl;
        return;
    }
    if (game.board[index].is_flagged) {
        game.board[index].is_flagged = false;
        game.flags_placed--;
        cout<<"Flag removed successsfully"<<endl;
    }
    else {
        if (game.flags_placed >= game.total_mines) {
            cout<<"You can not place more flags"<<endl;
        }
        game.board[index].is_flagged = true;
        game.flags_placed++;
        cout<<"Flag placed successfully"<<endl;
    }
    game.moves++;
}
bool load_test_layout(Game &game , const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        cout<<"Can not open the test layout file"<<endl;
        return false;
    }
    int rows , cols ,  mines;
    if(fscanf(file, "%d %d %d", &rows, &cols , &mines)!=3) {
        cout<<"Invalid file format"<<endl;
        return false;
    }
    if (rows != game.rows || cols != game.cols || mines != game.total_mines) {
        cout<<"layout dimensions or mine count do not match"<<endl;
        fclose(file);
        return false;
    }
    for (int i = 0; i < game.rows * game.cols; i++) {
        game.board[i].has_mine = false;
    }
    for (int i = 0; i < mines; i++) {
        int row , col;
        if (fscanf(file, "%d %d", &row, &col)!=2) {
            cout<<"Missing mine coordinates."<<endl;
            fclose(file);
            return false;
        }
        if (row < 0 || row >= game.rows || col < 0 || col >= game.cols) {
            cout<<"Invalid mine coordinates."<<endl;
            fclose(file);
            return false;
        }
        int index = row * game.cols + col;
        if (game.board[index].has_mine) {
            cout<<"Duplicate mine position."<<endl;
            fclose(file);
            return false;
        }
        game.board[index].has_mine = true;
    }
    fclose(file);
    cout<<"Test layout loaded successfully."<<endl;
    return true;
}