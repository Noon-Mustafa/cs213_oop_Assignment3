#include <iostream>
#include <memory>
#include "Infinity_XO.h"

int main(){
    auto ui=std::make_shared<InfinityConsoleUI>();
    auto board=std::make_shared<InfinityBoard>();
    auto players=ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}

/*
g++ -std=c++20 -I. Infinity_XO_main.cpp Infinity_XO.cpp -o infinity_xo.exe
.\infinity_xo.exe
*/

