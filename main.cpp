#include <iostream>
#include <memory>
#include "Infinity_XO.h"
#include "Numerical_Game.h"
#include "Board4x4.h"
#include "PyramidBoard.h"
#include "Memory_Game.h"
#include "Diamond.h"
#include "Misere_Game.h"
#include "Word_Game.h"
#include "5by5XO_Game.h"
#include "FourInARow.h"
#include "SUS.h"
#include"XO_Game.h"


int main() {
    int choice;

    
    while (true) {
        std::cout << "\n==============================\n"
        << "   FCAI Board Games Menu\n"
        <<"==============================\n";
        std::cout<< "\n1. Infinity XO\n";
        std::cout<< "2. Numerical Game\n";
        std::cout<< "3. 4x4 XO\n";
        std::cout<< "4. Pyramid XO\n";
        std::cout<< "5. Memory XO\n";
        std::cout<< "6. SUS\n";
        std::cout<< "7. Four-in-a-Row\n";
        std::cout<< "8. 5x5 XO\n";
        std::cout<< "9. Word Game\n";
        std::cout<< "10. Misere(Inverse) XO\n";
        std::cout<< "11. Diamond XO\n";
        std::cout<< "12.XO(classic)\n";
        std::cout<< "0. Exit\n";
        std::cout<< "Choice: ";
        std::cin>> choice;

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

            case 3: {
                auto ui = std::make_shared<Board4x4ConsoleUI>();
                auto board = std::make_shared<Board4x4>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 4: {
                auto ui = std::make_shared<PyramidConsoleUI>();
                auto board = std::make_shared<PyramidBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }
             
            case 5: {
                auto ui = std::make_shared<MemoryConsoleUI>();
                auto board = std::make_shared<MemoryBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 6:{
                auto ui = std::make_shared<SUSUI>();
                auto board = std::make_shared<SUSBoard>();
                ui->set_board(board);
               auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }
            
            case 7:{ 
                auto ui = std::make_shared<FourInARowUI>();
                auto board = std::make_shared<FourInARowBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 8:{
                auto ui = std::make_shared<FiveByFiveConsoleUI>();
                auto board = std::make_shared<FiveByFiveBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 9:{
                auto ui = std::make_shared<WordConsoleUI>();
                auto board = std::make_shared<WordBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 10:{
                auto ui = std::make_shared<MisereConsoleUI>();
                auto board = std::make_shared<MisereBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 11: {
                auto ui = std::make_shared<DiamondConsoleUI>();
                auto board = std::make_shared<DiamondBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
                game.run();
                break;
            }

            case 12:{
                auto ui = std::make_shared<XOConsoleUI>();
                auto board = std::make_shared<XOBoard>();
                auto players = ui->setup_players();
                bgf::GameEngine<char> game(board, players, ui);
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
