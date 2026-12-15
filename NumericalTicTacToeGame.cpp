
#include "NumericalTicTacToeGame.h"
#include "Game1.h"

#include <memory>

std::string NumericalTicTacToeGame::get_name() const {
    return "Numerical Tic-Tac-Toe";
}

std::string NumericalTicTacToeGame::get_description() const {
    return "A numerical 3x3 Tic-Tac-Toe game using numbers 1-9.";
}

std::string NumericalTicTacToeGame::get_rules() const {
    return
        "The board is 3x3.\n"
        "Player 1 uses odd numbers: 1, 3, 5, 7, 9.\n"
        "Player 2 uses even numbers: 2, 4, 6, 8.\n"
        "Each number can only be used once.\n"
        "The first player to complete a row, column, "
        "or diagonal with a sum of 15 wins.";
}

void NumericalTicTacToeGame::play() {
    auto board = std::make_shared<NumBoard>();
    auto ui = std::make_shared<NumericalUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();
}
