#include "PyramidTicTacToe.h"
#include <iostream>
#include <limits>

using namespace bgf;

bool PyramidBoard::valid_cell(int r, int c) const {
    if (r == 0) return c == 2;
    if (r == 1) return c >= 1 && c <= 3;
    if (r == 2) return c >= 0 && c <= 4;
    return false;
}

PyramidBoard::PyramidBoard() : Board<char>(3, 5, EMPTY) {}

bool PyramidBoard::update_board(const Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || !valid_cell(r, c) || board[r][c] != EMPTY)
        return false;
    if (s != 'X' && s != 'O') return false;
    board[r][c] = s;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const Player<char>& player) const {
    const char s = player.get_symbol();
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != s) continue;
            for (int d = 0; d < 4; ++d) {
                int r2 = r + dr[d], c2 = c + dc[d];
                int r3 = r + 2 * dr[d], c3 = c + 2 * dc[d];
                if (in_bounds(r2, c2) && in_bounds(r3, c3) &&
                    valid_cell(r2, c2) && valid_cell(r3, c3) &&
                    board[r2][c2] == s && board[r3][c3] == s)
                    return true;
            }
        }
    }
    return false;
}

bool PyramidBoard::is_draw(const Player<char>&) const {
    return n_moves == 9;
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    auto shown = board;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (!valid_cell(r, c)) shown[r][c] = ' ';
    return shown;
}

std::vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (valid_cell(r, c) && board[r][c] == EMPTY)
                moves.emplace_back(r, c, symbol);
    return moves;
}

std::array<std::shared_ptr<Player<char>>, 2> PyramidUI::setup_players() {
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

std::optional<Move<char>> PyramidUI::get_human_move(const Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    // Silently discard any extra input left on the line after the two numbers.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return Move<char>(r, c, player.get_symbol());
}
