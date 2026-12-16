#ifndef BOARD4X4_H
#define BOARD4X4_H

#include "BoardGame_Framework.h"
using namespace bgf;

class Board4x4: public Board<char> {
    public:
        Board4x4(): Board<char>(4, 4, '.') {
            board[0][0] = 'O';
            board[0][1] = 'X';
            board[0][2] = 'O';
            board[0][3] = 'X';

            board[3][0] = 'X';
            board[3][1] = 'O';
            board[3][2] = 'X';
            board[3][3] = 'O';
        }

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
        int evaluate_position(char symbol) const;
};

class Board4x4SmartPlayer : public bgf::Player<char> {
public:
    Board4x4SmartPlayer(std::string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    std::optional<Move<char>> choose_move() override;
};



class Board4x4ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Board4x4ConsoleUI() : ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};

#endif
