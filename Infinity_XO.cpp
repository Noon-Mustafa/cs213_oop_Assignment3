#include "Infinity_XO.h"
#include <iostream>
#include <limits>

InfinityBoard::InfinityBoard(): bgf::Board<char>(3, 3, '.') {
    
}

bool InfinityBoard::update_board(const bgf::Move<char>& move){
    int x= move.get_x();
    int y= move.get_y();
    char symbol= move.get_symbol();

    if (!in_bounds(x, y) || board[x][y]!=BLANK || (symbol!= 'X' && symbol!= 'O')) {
        return false;
    }
    std::queue<std::pair<int, int>>& moves= (symbol== 'X') ? x_moves : o_moves;

    board[x][y]= symbol;
    moves.push({x, y});

    if (moves.size()>3){
        auto oldest= moves.front();
        board[oldest.first][oldest.second]= BLANK;
        moves.pop();
    }

    n_moves++;
    return true; 
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const{
    char s= player.get_symbol();
    int count= 0;

    for (int i= 0; i< rows; ++i) {
        for (int j= 0; j< columns; ++j) {
            if (board[i][j]== s) {
                count++;
                if (count>= 3) return true;
            } else {
                count= 0;
            }
        }
        count= 0;
    }

    for (int j= 0; j< columns; ++j) {
        for (int i= 0; i< rows; ++i) {
            if (board[i][j]== s) {
                count++;
                if (count>= 3) return true;
            } else {
                count= 0;
            }
        }
        count= 0;
    }
    if (board[0][0]== s && board[1][1]== s && board[2][2]== s){
        return true;
    }
    if (board[0][2]== s && board[1][1]== s && board[2][0]== s){ 
        return true;
    }


    return false;
}


bool InfinityBoard::is_draw(const bgf::Player<char>& player) const{
    return false; 
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    for (int i= 0; i< rows; ++i) {
        for (int j= 0; j< columns; ++j) {
            if (board[i][j]== BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3){
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i= 0;i < 2; ++i) {
        std::string name;
        int choice;

        std::cout<<"Enter Player "<<(i + 1)<<" name: ";
        std::cin>>name;

        char symbol= (i== 0)? 'X':'O';

        while (true) {
            std::cout<<"Choose Player "<< (i + 1)<<" type:\n"
                    <<"1. Human\n"
                    <<"2. Random Computer\n"
                    <<"3. Smart AI\n"
                    <<"Choice:";
            std::cin>>choice;

            char symbol= (i== 0)? 'X':'O';
            if (choice== 2) {
                players[i]= std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            } else if (choice== 3) {
                std::cout<<"Smart AI is not implemented yet. Please choose another option.\n";
            } else if (choice== 1) {
                players[i]= std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            } else {
                std::cout<<"Invalid choice. Please try again.\n";
            }
        }
        
    }

    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout<<"\n"<<player.get_name()<<" ("<<player.get_symbol()<<"), enter x and y (0 to 2): ";

    while (!(std::cin>>x>>y) || x< 0 || x> 2 || y< 0 || y> 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout<<"Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}