#include "Word_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <set>
#include <string>
#include <fstream>
#include <random>
#include <cstdlib>

// ==================== XOBoard ====================

WordBoard::WordBoard()
: bgf::Board<char>(3, 3, BLANK) {
        std::ifstream file("dic.txt");
    if (!file) {
        std::cout << "Could not open dic.txt\n";
    }
        std::string word;
        while (file >> word) {
            dictionary.insert(word);
        }

    }

bool WordBoard::is_word(char letter1, char letter2, char letter3) const {
    std::string word;
    word += std::toupper(letter1);
    word += std::toupper(letter2);
    word += std::toupper(letter3);
    return dictionary.count(word) > 0;
}
bool WordBoard::update_board(const bgf::Move<char>& move) {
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

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {

    for (int i = 0; i < 3; ++i) {
        if (is_word(board[i][0] , board[i][1] ,board[i][2])  ||
           is_word(board[i][2] , board[i][1] ,board[i][0] )||
           is_word (board[0][i] , board[1][i] , board[2][i] )||
           is_word (board[2][i] , board[1][i] , board[0][i] )){
            return true;
        }
    }

    return  is_word(board[0][0] , board[1][1] ,board[2][2] ) ||
        is_word(board[2][2] , board[1][1] ,board[0][0] ) ||
       is_word (board[0][2] ,board[1][1] , board[2][0] )||
     is_word (board[2][0] ,board[1][1] , board[0][2]);
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ====================WordRandomPlayer=====================
WordRandomPlayer::WordRandomPlayer(std::string name, char symbol)
    : bgf::RandomPlayer<char>(std::move(name), symbol) {
}

std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    auto move = bgf::RandomPlayer<char>::choose_move();
    if (!move) return std::nullopt;

    char letter = 'A' + rand() % 26;
    return bgf::Move<char>(move->get_x(), move->get_y(), letter);
}
// ==================== XOMinimaxPlayer ====================
WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> cells = sim_board->get_valid_moves(this->symbol);
    if (cells.empty()) return std::nullopt;

    bgf::Player<char> probe("probe", this->symbol, bgf::PlayerType::AI);

    for (const auto& cell : cells) {
        for (char c = 'A'; c <= 'Z'; ++c) {
            bgf::Move<char> move(cell.get_x(), cell.get_y(), c);
            sim_board->update_board(move);
            bool wins = sim_board->is_win(probe);
            sim_board->undo_move(move);
            if (wins) return move;
        }
    }

    for (const auto& cell : cells) {
        for (char c = 'A'; c <= 'Z'; ++c) {
            bgf::Move<char> move(cell.get_x(), cell.get_y(), c);
            sim_board->update_board(move);

            bool safe = true;
            for (const auto& next : sim_board->get_valid_moves(this->symbol)) {
                for (char d = 'A'; d <= 'Z' && safe; ++d) {
                    bgf::Move<char> reply(next.get_x(), next.get_y(), d);
                    sim_board->update_board(reply);
                    if (sim_board->is_win(probe)) safe = false;
                    sim_board->undo_move(reply);
                }
                if (!safe) break;
            }

            sim_board->undo_move(move);
            if (safe) return move;
        }
    }

    return bgf::Move<char>(cells[0].get_x(), cells[0].get_y(), 'A');
}


// ==================== XOConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<WordRandomPlayer>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and your letter: ";

    while (!(std::cin >> x >> y>> letter) || x < 0 || x > 2 || y < 0 || y > 2||!std::isalpha(letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and your letter: ";
    }

    return bgf::Move<char>(x, y, letter);
}