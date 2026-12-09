#include <iostream>
using namespace std;
#include <random>
#include <ctime>
#include "minesweeper.h"

// first make structs then
//get row and col user then make arr
//bBUT DELETE THE ARRAY fisrt write main and del the arr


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
void place_mine(Game &game) {

    mt19937 generator(time(0)); // generator is variable

    uniform_int_distribution<int> randomrow(0,game.rows-1); // if 5 *5 then random wil be fro  0 - 4
    uniform_int_distribution<int> randomcol(0,game.cols-1);//(<int> templete)generates random int within an enclosive range() where every integer had equal prob of being chosem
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
bool is_valid_position(const Game &game, int row, int col)
{
    return row >= 0 && row < game.rows &&
           col >= 0 && col < game.cols;
}
void calculate_numbers(Game &game) {

    for (int row = 0 ; row < game.rows; row++){
        for (int col = 0 ; col < game.cols; col++){

            int index = row * game.cols + col;
            if (game.board[index].has_mine){
                continue;
            }
            int count = 0;
            for (int checkrow = -1 ; checkrow <= 1 ; checkrow++) {
                for (int checkcol = -1 ; checkcol <= 1 ; checkcol++) {

                    if (checkrow == 0 && checkcol == 0) {
                        continue;  // if its YOU skip
                    }
                    int newrow = row + checkrow; // 4*5 board row = 1.col = 2 acha so index = 7  check row = 1 + -1 = 0
                    int newcol = col + checkcol;// new col = 2 + 1 = 3 so checking (0,3) top right .
                    //dr = -1 dc = 0 ; cell(3,4) new row ,new col = (2,4) which is directly above the the cell 0,0/ YOU
                    if (is_valid_position(game,newrow,newcol)) {

                        // now agian check for mine
                        if (is_mine(game , newrow , newcol)) {
                            count++;
                        }
                    }
                }//cell check col end
            }// cell check row end
            // because after checking now moving to next cell
            game.board[index].adj_mines = count;
        }//col end
    }//row end
}
void first_move_safety(Game &game, int row, int col) {

    if (game.first_move == false) {
        return ;
    }
    if (is_mine(game, row, col) == false) {
        game.first_move = false;
        return;
    }

    for (int i =0; i < game.rows; i++) {
        bool movemine = false;

        for (int j = 0; j < game.cols; j++) {

            int putting_mine_in_next_free_space = i * game.cols + j;

            if (game.board[putting_mine_in_next_free_space].has_mine == false) {

                int first_move_index = row * game.cols + col;

                game.board[first_move_index].has_mine = false;

                game.board[putting_mine_in_next_free_space].has_mine = true;

                movemine = true;
                break;
            }
        }// col loop end
        if (movemine) { // 0 row kai sare col check karke then do next row
            break;
        }
    }//row loop end
    calculate_numbers(game);
    game.first_move = false;

}
void reveal_cell(Game &game, int row, int col) {
    if (game.game_over) {
        return;
    }
    if (!is_valid_position(game,row,col)) {
        cout <<" it is not a valid position" << endl;
        return;
    }
    int index = row * game.cols + col;

    if (game.board[index].is_flagged) {
        cout<<" this cell is flagged"<<endl;
        return;
    }
    if (game.board[index].is_revealed) {
        cout << "this cell is already revealed "<<endl;
        return;
    }

    game.moves ++ ;

    if (is_mine(game,row,col)) {

        game.board[index].is_revealed = true;
        game.game_over = true;
        game.won = false;

        cout <<"you hit a mine. GAME OVER!"<<endl;
        return;
    }
    game.board[index].is_revealed = true;
    cout << " cell revealed" << endl;

    // check for win: every non-mine cell revealed
    int revealed = 0;
    for (int i = 0; i < game.rows * game.cols; i++) {
        if (game.board[i].is_revealed && !game.board[i].has_mine)
            revealed++;
    }
    if (revealed == game.rows * game.cols - game.total_mines) {
        game.won = true;
        game.game_over = true;
        cout << "YOU WIN!" << endl;
    }

}
// phase 2
void flood_fill(Game &game, int row, int col) {
    if (!(is_valid_position(game,row,col))) {
        return;
    }
    int index = row * game.cols + col;

    if (game.board[index].is_revealed) {
        return;
    }
    if (game.board[index].has_mine) {
        return;
    }
    if (game.board[index].is_flagged) {
        return;
    }
    game.board[index].is_revealed = true; // mein already reavel cell moves ++ hence only change struct
    if (game.board[index].adj_mines > 0 ) {
        return;
    }
    for (int checkrow = -1 ; checkrow <= 1 ; checkrow++) {
        for (int checkcol = -1 ; checkcol <= 1 ; checkcol++) {
            if (checkrow == 0 && checkcol == 0) {
                        continue;  // if its YOU skip
            }
            int newrow = row + checkrow; // 4*5 board row = 1.col = 2 acha so index = 7  check row = 1 + -1 = 0
            int newcol = col + checkcol;// new col = 2 + 1 = 3 so checking (0,3) top right .
                    //dr = -1 dc = 0 ; cell(3,4) new row ,new col = (2,4) which is directly above the the cell 0,0/ YOU
            flood_fill(game,newrow,newcol);
        }//cell check col end
    }// cell check row end
}


void check_win(Game &game) {
    for (int row = 0 ; row < game.rows; row++) {
        for (int col = 0 ; col < game.cols; col++) {
            int index = row * game.cols + col;
            if (game.board[index].has_mine == false) {
                if (game.board[index].is_revealed == false) {
                    return;
                }
            }
        }
    }
    game.won = true;
    game.game_over = true;
}

// lets start with hint system
// dleteing all unneccary files