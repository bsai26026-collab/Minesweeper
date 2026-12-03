#include <iostream>
#include <fstream>
#include <cstdio>
#include <fstring>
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
bool load_test_layout(Game &game , const char *filename, int row,int col) {
    FILE *file = fopen(filename, "r");
    if (file == nullptr) {
        cout<<"Can not open the test layout file"<<endl;
        return false;
    }
    for (int i = 0; i < game.rows * game.cols; i++) {
        game.board[i].has_mine = false;
    }//to clear previous mine positions

    int rows , cols ;
    int count = 0;
    while (true) {
        int result = fscanf(file, "%d %d ", &rows, &cols) ;
        if (result == EOF) {
            break;
        }
        if (result != 2 ) {
            cout<<"Invalid layout file format."<<endl;
            fclose(file);
            return false;
        }
        if (row < 0 || row >= game.rows || col < 0 || col >= game.cols) {
            cout<<"Invalid mine coordinates."<<endl;
            fclose(file);
            return false;
        }//Checking coordinates.
        int index = row * game.cols + col;
        if (game.board[index].has_mine) {
            cout<<"Duplicate mine position."<<endl;
            fclose(file);
            return false;
        }//checking duplicate.
        game.board[index].has_mine = true;
        count++;
        if (count>=game.total_mines) {
            cout<<"too many mines in layout file."<<endl;
            fclose(file);
            return false;
        }
    }
    fclose(file);
    if (count != game.total_mines) {
        cout<<"Incorrect number of mines in file."<<endl;
        return false;
    }
    calculate_numbers(game);   //for recalculating neighbor mines
    cout<<"Test layout loaded successfully."<<endl;
    return true;
}
bool get_player_command(char &command, int row, int col) {
    string input;
    char extra;
    cout<<"ENTER COMMAND: "<<endl;
    if (!getline(cin >> ws, input)) {
        return false;
    }
    int result = sscanf(input.c_str(), "%c %d %d %c", &command, &extra, &row ,&extra);
    // to check command format
    if (result == 1 && command == 'q') {
        return true;
    }// Quit command.
    if (result == 3 && (command == 'r' || command == 'f')) {
        return true;
    }//Revael or flag command.
    cout<<"Invalid command. TRY 'r' To reveal , 'f' To flag or 'q' To quit."<<endl;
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
            if (game.board[index].is_flagged) {
                cout<<"Remove the flag before revealing the cell."<<endl;
                continue;
            }
            reveal_cell(game, row, col);
            game.moves++;
        }  //reveal commands,
        else if (command == 'f') {
            if (game.board[index].is_revealed) {
                cout<<"CAN NOT FLAG A REVEALED CELL."<<endl;
                continue;
            }
            flag_cell(game, row, col);
            game.moves++;
        }   //flag commands...
    }
    if (game.game_over) {
        display_board(game,true);
        cout<<"GAME OVER"<<endl;
    }//final board after loss.
    display_status(game);
}