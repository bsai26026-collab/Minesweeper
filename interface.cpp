#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <sstream>
# include <iomanip>
using namespace std;
#include "minesweeper.h"


void display_board(const Game &game, bool show_mines)
{
    cout << "\n";
    cout << setw(4)<<" ";
    for (int c = 0; c < game.cols; c++)          //for coloumns.
    {
        cout << setw(4)<< c+1;
    }
    cout << '\n';

    for (int r = 0; r < game.rows; r++)         //for rows
    {
        cout <<setw(4)<< r+1;
        for (int c = 0; c < game.cols; c++) {
            int index = r*game.cols + c;
            char symbol;
            if (show_mines && game.board[index].has_mine){
                symbol = '*';
            }
            else if (game.board[index].is_flagged){
                symbol = 'F';
            }
            else if (!game.board[index].is_revealed){
                symbol = '#';
            }
            else if (game.board[index].has_mine){
                symbol = '*';
            }
            else
            {
                cout <<setw(4)<< game.board[index].adj_mines ;
                continue;
            }
            cout <<setw(4)<< symbol;
        }
        cout <<'\n';
    }

}
void display_status(const Game &game) {
    cout<<"\n-----------------------"<<endl;
    cout<<"Mines left: "<<game.total_mines - game.flags_placed<<endl;
    cout<<"Moves: "<<game.moves<<endl;
    cout<<"-----------------------"<<endl;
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
            return;
        }
        game.board[index].is_flagged = true;
        game.flags_placed++;
        cout<<"Flag placed successfully"<<endl;
    }
    game.moves++;
}
// bool load_test_layout(Game &game , const char *filename) {
//
//     FILE *file = fopen(filename, "r");
//     if (file == nullptr) {
//         cout<<"Can not open the test layout file"<<endl;
//         return false;
//     }
//     for (int i = 0; i < game.rows * game.cols; i++) {
//         game.board[i].has_mine = false;
//     }//to clear previous mine positions
//
//     int rows , cols ;
//     int count = 0;
//     while (true) {
//         int result = fscanf(file, "%d %d ", &rows, &cols) ;
//         if (result == EOF) {
//             break;
//         }
//         if (result != 2 ) {
//             cout<<"Invalid layout file format."<<endl;
//             fclose(file);
//             return false;
//         }
//         if (rows < 0 || rows >= game.rows || cols < 0 || cols >= game.cols) {
//             cout<<"Invalid mine coordinates."<<endl;
//             fclose(file);
//             return false;
//         }//Checking coordinates.
//         int index = rows * game.cols + cols;
//         if (game.board[index].has_mine) {
//             cout<<"Duplicate mine position."<<endl;
//             fclose(file);
//             return false;
//         }//checking duplicate.
//         game.board[index].has_mine = true;
//         count++;
//         if (count > game.total_mines) {
//             cout<<"too many mines in layout file."<<endl;
//             fclose(file);
//             return false;
//         }
//     }
//     fclose(file);
//     if (count != game.total_mines) {
//         cout<<"Incorrect number of mines in file."<<endl;
//         return false;
//     }
//     calculate_numbers(game);   //for recalculating neighbor mines
//     cout<<"Test layout loaded successfully."<<endl;
//     return true;
// }
bool get_player_command(char &command, int &row, int &col)
{
    string input;

    cout << "ENTER COMMAND: ";

    if (!getline(cin >> ws, input))
        return false;

    stringstream ss(input);

    ss >> command;

    if (command == 'q')
    {
        string extra;
        if (ss >> extra)
            command = '?';
        return true;
    }

    if (command == 'r' || command == 'f')
    {
        string extra;

        if (ss >> row >> col && !(ss >> extra))
        {
            // Convert player's 1-based coordinates to 0-based indexes.
            row--;
            col--;
            return true;
        }
    }

    cout << "Invalid command. Use r row col, f row col, or q."
         << endl;

    command = '?';
    return true;
}
void play_game(Game &game) {
    int row, col;
    char command;
    while (!game.game_over) {
        display_board(game);
        display_status(game);
        if (!get_player_command(command, row, col)) {
            cout<<"input ends ..... exiting game."<<endl;
            break;
        }
        if (command == 'q') {
            cout<<"THANKS FOR PLAYING."<<endl;
            break;
        } //quiting
        if (command == '?') {
            continue;
        } //invalid command.
        if (row < 0 || row >= game.rows || col < 0 || col >= game.cols) {
            cout<<"Invalid Coordinates."<<endl;
            continue;
        } //validate coordinates.
        int index = row * game.cols + col;
        if (command == 'r') {
            if (game.first_move) {
                first_move_safety(game, row, col);
            }
            reveal_cell(game, row, col);
            //reveal commands,
        }
        else if (command == 'f'){
            flag_cell(game, row, col);//flag commands...
        }
    }
    if (game.game_over) {
        display_board(game, true);
    }
    if (game.won) {
        cout << "CONGRATULATIONS, YOU WON!" << endl;
    }
    else{
        cout << "GAME OVER" << endl;
    }

}
/* bro this is rija
 *1) i have written hint function so you
 * need to change the function in hwich you check commads
 * add 'h' for hint it will not need row and col with it becuase
 * hint doesnt need it agr hint hogi tou mile gi (hope you get what imtyrnna say)
 * 2)you need to make the grid
 *3) stats file as well becuase i dont wanna do it (very truthfull)
 * if you do you work the only thing will be left is the music
 * im leaving gonna do ict lab 13 now byeee
 * its 4.46 am btw hehehe
also very imp :
4) display mein cout instruction like reavle quit flag and hint


*/
