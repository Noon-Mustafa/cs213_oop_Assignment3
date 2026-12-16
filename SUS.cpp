#include "SUS.h"
#include <iostream>
#include <limits>

using namespace bgf;

SUSBoard::SUSBoard() : Board<char>(3, 3, EMPTY) {}

int& SUSBoard::score_of(char symbol) {
    return symbol == 'S' ? score_s : score_u;
}

int SUSBoard::get_score(char symbol) const {
    return symbol == 'S' ? score_s : score_u;
}

bool SUSBoard::is_full() const {
    return n_moves == rows * columns;
}

int SUSBoard::count_sus(int r, int c) const {
    int count = 0;

    if (board[r][c] == 'S') {
        // The new S is one end of the sequence: look in all 8 directions for U then S.
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int r2 = r + dr, c2 = c + dc;
                int r3 = r + 2 * dr, c3 = c + 2 * dc;
                if (in_bounds(r2, c2) && in_bounds(r3, c3) &&
                    board[r2][c2] == 'U' && board[r3][c3] == 'S')
                    ++count;
            }
        }
    } else if (board[r][c] == 'U') {
        // The new U is the middle: it needs an S on both sides along one of 4 axes.
        const int dr[4] = {0, 1, 1, 1};
        const int dc[4] = {1, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            int r1 = r - dr[d], c1 = c - dc[d];
            int r2 = r + dr[d], c2 = c + dc[d];
            if (in_bounds(r1, c1) && in_bounds(r2, c2) &&
                board[r1][c1] == 'S' && board[r2][c2] == 'S')
                ++count;
        }
    }
    return count;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != EMPTY) return false;
    if (s != 'S' && s != 'U') return false;

    board[r][c] = s;
    ++n_moves;
    score_of(s) += count_sus(r, c);
    return true;
}

// The result is decided only when the board is full (the Engine calls these after every move).
bool SUSBoard::is_win(const Player<char>& player) const {
    if (!is_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S' ? 'U' : 'S');
    return get_score(me) > get_score(other);
}

// The last mover can also be the loser, so the Engine's is_lose check matters here.
bool SUSBoard::is_lose(const Player<char>& player) const {
    if (!is_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S' ? 'U' : 'S');
    return get_score(me) < get_score(other);
}

bool SUSBoard::is_draw(const Player<char>&) const {
    return is_full() && score_s == score_u;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == EMPTY) return false;

    score_of(board[r][c]) -= count_sus(r, c);
    board[r][c] = EMPTY;
    --n_moves;
    return true;
}

std::unique_ptr<Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);  // copies the scores too
}

std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == EMPTY)
                moves.emplace_back(r, c, symbol);
    return moves;
}

void SUSUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    ConsoleUI<char>::display_board_matrix(matrix);
    if (score_board)
        std::cout << "Score  S: " << score_board->get_score('S')
                  << "   U: " << score_board->get_score('U') << "\n";
}

std::array<std::shared_ptr<Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        // Assumption: Player 1 is always S and Player 2 is always U.
        std::string label = (i == 0 ? "Player 1 (S)" : "Player 2 (U)");
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        char symbol = (i == 0 ? 'S' : 'U');

        if (type == PlayerType::HUMAN)
            players[i] = std::make_shared<Player<char>>(name, symbol, type);
        else
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbol);
    }
    return players;
}

std::optional<Move<char>> SUSUI::get_human_move(const Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (each 0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    // Silently discard any extra input left on the line after the two numbers.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return Move<char>(r, c, player.get_symbol());
}
