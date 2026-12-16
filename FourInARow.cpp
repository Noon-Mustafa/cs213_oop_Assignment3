#include "FourInARow.h"
#include <iostream>
#include <limits>

using namespace bgf;

FourInARowBoard::FourInARowBoard() : Board<char>(6, 7, EMPTY) {}

int FourInARowBoard::landing_row(int column) const {
    if (column < 0 || column >= columns) return -1;
    for (int r = rows - 1; r >= 0; --r)  // row rows-1 is the bottom
        if (board[r][column] == EMPTY) return r;
    return -1;
}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int c = move.get_y();
    char s = move.get_symbol();
    if (s != 'X' && s != 'O') return false;

    int r = landing_row(c);
    if (r < 0) return false;  // column out of range or full

    board[r][c] = s;
    ++n_moves;
    return true;
}

bool FourInARowBoard::has_four(char symbol) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                bool all = true;
                for (int k = 1; k < 4 && all; ++k) {
                    int rr = r + k * dr[d], cc = c + k * dc[d];
                    if (!in_bounds(rr, cc) || board[rr][cc] != symbol) all = false;
                }
                if (all) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const Player<char>&) const {
    // The Engine checks is_win first, so a full board here has no winner.
    return n_moves == rows * columns;
}

bool FourInARowBoard::undo_move(const Move<char>& move) {
    int c = move.get_y();
    if (c < 0 || c >= columns) return false;
    for (int r = 0; r < rows; ++r) {  // topmost piece in the column
        if (board[r][c] != EMPTY) {
            board[r][c] = EMPTY;
            --n_moves;
            return true;
        }
    }
    return false;
}

std::unique_ptr<Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        int r = landing_row(c);
        if (r >= 0) moves.emplace_back(r, c, symbol);
    }
    return moves;
}

std::array<std::shared_ptr<Player<char>>, 2> FourInARowUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0 ? "Player 1 (X)" : "Player 2 (O)");
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        char symbol = (i == 0 ? 'X' : 'O');

        if (type == PlayerType::HUMAN)
            players[i] = std::make_shared<Player<char>>(name, symbol, type);
        else
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbol);
    }
    return players;
}

std::optional<Move<char>> FourInARowUI::get_human_move(const Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter a column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    // Silently discard any extra input left on the line after the number.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Only the column matters; the Board works out the row.
    return Move<char>(0, col, player.get_symbol());
}
