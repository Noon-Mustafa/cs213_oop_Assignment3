#include "5by5XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int FiveByFiveBoard::count_sequences(char s) const {
    int count = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (in_bounds(i, j + 2) &&
                board[i][j]     == s &&
                board[i][j + 1] == s &&
                board[i][j + 2] == s) {
                ++count;
                }

            if (in_bounds(i + 2, j) &&
                board[i][j]     == s &&
                board[i + 1][j] == s &&
                board[i + 2][j] == s) {
                ++count;
                }

            if (in_bounds(i + 2, j + 2) &&
                board[i][j]         == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j + 2] == s) {
                ++count;
            }

            if (in_bounds(i + 2, j - 2) &&
                board[i][j]         == s &&
                board[i + 1][j - 1] == s &&
                board[i + 2][j - 2] == s) {
                ++count;
                }
        }
    }
    return count;
}


bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char player1_symbol = player.get_symbol();
    char player2_symbol;
    if (player1_symbol == 'X') {
        player2_symbol = 'O';
    }
    else {
        player2_symbol = 'X';
    }

    int player1_count = count_sequences(player1_symbol);
    int player2_count = count_sequences(player2_symbol);

    if (player1_count > player2_count) {
        return true;
    }
    return false;
}


bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves < 24) return false;
    char player1_symbol = player.get_symbol();
    char player2_symbol ;
    if (player1_symbol == 'X') {
        player2_symbol = 'O';
    }
    else {
        player2_symbol = 'X';
    }

    return count_sequences(player1_symbol) == count_sequences(player2_symbol);
}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char player1_symbol = player.get_symbol();
    char player2_symbol;
    if (player1_symbol == 'X') {
        player2_symbol = 'O';
    }
    else {
        player2_symbol = 'X';
    }

    int player1_count = count_sequences(player1_symbol);
    int player2_count = count_sequences(player2_symbol);

    if (player1_count < player2_count) {
        return true;
    }
    return false;
}
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ==================== XOMinimaxPlayer =================

static int count_for_symbol(const bgf::Board<char>& board, char s) {
    int count = 0;
    for (int i = 0; i < board.get_rows(); ++i) {
        for (int j = 0; j < board.get_columns(); ++j) {
            if (board.in_bounds(i, j + 2) &&
                board.get_cell(i, j) == s &&
                board.get_cell(i, j + 1) == s &&
                board.get_cell(i, j + 2) == s) ++count;

            if (board.in_bounds(i + 2, j) &&
                board.get_cell(i, j) == s &&
                board.get_cell(i + 1, j) == s &&
                board.get_cell(i + 2, j) == s) ++count;

            if (board.in_bounds(i + 2, j + 2) &&
                board.get_cell(i, j) == s &&
                board.get_cell(i + 1, j + 1) == s &&
                board.get_cell(i + 2, j + 2) == s) ++count;

            if (board.in_bounds(i + 2, j - 2) &&
                board.get_cell(i, j) == s &&
                board.get_cell(i + 1, j - 1) == s &&
                board.get_cell(i + 2, j - 2) == s) ++count;
        }
    }
    return count;
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    char other = (this->symbol == 'X') ? 'O' : 'X';

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = count_for_symbol(*sim_board, this->symbol)
                  - count_for_symbol(*sim_board, other);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== XOConsoleUI ====================

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}