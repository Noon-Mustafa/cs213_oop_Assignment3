#pragma once

#include "../BoardGame_Framework.h"

// SUS: 3x3 board. Player 1 always places 'S', Player 2 always places 'U'.
// A player scores a point for every S-U-S sequence (row, column or diagonal)
// that their move completes. The game ends when the board is full and the
// player with more points wins.
class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = '-';
    int score_s = 0;
    int score_u = 0;

    int& score_of(char symbol);
    bool is_full() const;
    // Number of S-U-S sequences that pass through (r, c) using the letter placed there.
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

    // Lets the UI print the current scores under the board.
    void set_board(std::shared_ptr<const SUSBoard> board) { score_board = board; }

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
