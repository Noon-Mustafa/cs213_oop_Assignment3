#include "PyramidTicTacToe.h"
#include <memory>

int main() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
