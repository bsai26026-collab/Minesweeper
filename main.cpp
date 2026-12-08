#include <iostream>
#include "minesweeper.h"
using namespace std;

int q1_main(){
    Game game{};

    // Sep 1: Create board and initialize game
    creategame(game);

    if (game.board == nullptr)
    {
        cout << "Unable to create game!" << endl;
        return 1;
    }


    place_mine(game);
    calculate_numbers(game);
    play_game(game);



    delete[] game.board;
    game.board = nullptr;

    cout << "Thanks for playing Minesweeper!" << endl;

    return 0;
}
