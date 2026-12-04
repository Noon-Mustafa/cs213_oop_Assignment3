#include <iostream>
#include <memory>
#include"Numerical_Game.h"

int main(){
    auto ui=std::make_shared<NumericalConsoleUI>();
    auto board=std::make_shared<NumericalBoard>();
    auto players=ui ->setup_players();
    bgf::GameEngine<int>game(board,players,ui);
    game.run();

    return 0;
}
/*g++ -std=c++20 -I. NumericalGame_main.cpp Numerical_Game.cpp -o numerical_game.exe
.\numerical_game.exe
*/