#pragma once

#include "BoardGame_Framework.h"


class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = '-';
    int score_s = 0;
    int score_u = 0;

    int& score_of(char symbol);
    bool is_full() const;
    int count_sus(int r, int c) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};

class SUSUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const SUSBoard> score_board;

public:
    using bgf::ConsoleUI<char>::ConsoleUI;

    void set_board(std::shared_ptr<const SUSBoard> board) { score_board = board; }

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};