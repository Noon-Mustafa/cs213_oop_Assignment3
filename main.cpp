#include <iostream>
#include <memory>
#include "Infinity_XO.h"
#include "Numerical_Game.h"

int main() {
    int choice;

    
    while (true) {
        std::cout << "\n==============================\n"
        << "   FCAI Board Games Menu\n"
        <<"==============================\n";
        std::cout << "\n1. Infinity XO\n";
        std::cout << "2. Numerical Game\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                auto ui = std::make_shared<InfinityConsoleUI>();
                auto board = std::make_shared<InfinityBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }
            case 2: {
                auto ui = std::make_shared<NumericalConsoleUI>();
                auto board = std::make_shared<NumericalBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<int> game(board, players, ui);
                game.run();
                break;
            }
            case 0:
                return 0;
            default:
                std::cout << "Wrong choice!\n";
                break;
        }
    }
}