#include "SUS.h"
#include <memory>

int main() {
    auto ui = std::make_shared<SUSUI>();
    auto board = std::make_shared<SUSBoard>();
    ui->set_board(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
