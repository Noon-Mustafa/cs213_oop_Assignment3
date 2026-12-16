#include "FourByFourTicTacToe.h"
#include <memory>

int main() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
