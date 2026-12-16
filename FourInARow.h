#pragma once

#include "../BoardGame_Framework.h"

// Four-in-a-row (Connect Four): 6 rows x 7 columns, X starts.
// The player only chooses a COLUMN. The Board decides the row (gravity):
// update_board() ignores move.get_x() and drops the piece to the lowest empty
// cell of column move.get_y(). get_valid_moves() returns, for each non-full
// column, a move whose x is the row the piece would land in.
class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = '-';
    bool has_four(char symbol) const;
    int landing_row(int column) const;  // -1 if the column is full

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowUI : public bgf::ConsoleUI<char> {
public:
    using bgf::ConsoleUI<char>::ConsoleUI;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
