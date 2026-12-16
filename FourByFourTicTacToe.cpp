#include "FourByFourTicTacToe.h"
#include <cstdlib>
#include <iostream>
#include <limits>

using namespace bgf;

bool FourByFourBoard::has_three(char symbol) const {
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int r2 = r + dr[d], c2 = c + dc[d];
                int r3 = r + 2 * dr[d], c3 = c + 2 * dc[d];
                if (in_bounds(r2, c2) && in_bounds(r3, c3) &&
                    board[r2][c2] == symbol && board[r3][c3] == symbol)
                    return true;
            }
        }
    }
    return false;
}

FourByFourBoard::FourByFourBoard() : Board<char>(4, 4, EMPTY) {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const Move<char>& move) {
    if (!move.has_origin()) return false;

    int to_r = move.get_x(), to_c = move.get_y();
    auto origin = move.get_origin();
    int from_r = origin->first, from_c = origin->second;
    char symbol = move.get_symbol();

    if (!in_bounds(from_r, from_c) || !in_bounds(to_r, to_c)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[from_r][from_c] != symbol || board[to_r][to_c] != EMPTY)
        return false;

    int distance = std::abs(from_r - to_r) + std::abs(from_c - to_c);
    if (distance != 1) return false;

    board[from_r][from_c] = EMPTY;
    board[to_r][to_c] = symbol;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const Player<char>& player) const {
    if (has_three(player.get_symbol())) return true;

    // Assumption: a player wins if the opponent has no legal move.
    char opponent = (player.get_symbol() == 'X' ? 'O' : 'X');
    return get_valid_moves(opponent).empty();
}

bool FourByFourBoard::is_draw(const Player<char>&) const {
    // No draw condition is defined here; confirm the rule with the instructor.
    return false;
}

std::vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (in_bounds(nr, nc) && board[nr][nc] == EMPTY)
                    moves.emplace_back(nr, nc, symbol, r, c);
            }
        }
    }
    return moves;
}

std::array<std::shared_ptr<Player<char>>, 2> FourByFourUI::setup_players() {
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

std::optional<Move<char>> FourByFourUI::get_human_move(const Player<char>& player) {
    int from_r, from_c, to_r, to_c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM row column, then TO row column (each 0-3): ";

    if (!(std::cin >> from_r >> from_c >> to_r >> to_c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    // Silently discard any extra input left on the line after the four numbers.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return Move<char>(to_r, to_c, player.get_symbol(), from_r, from_c);
}
