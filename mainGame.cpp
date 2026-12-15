
#include <iostream>
#include <memory>

#include "memory_Tic-Tac-toe.h"

int main() {

    // Create the game board
    auto board =
        std::make_shared<bgf::MemoryTicTacToeBoard>();


    // Create the user interface
    auto ui =
        std::make_shared<bgf::MemoryTicTacToeUI>();


    // Setup the two players
    auto players = ui->setup_players();


    // Create the game engine
    bgf::GameEngine<char> game(
        board,
        players,
        ui
    );


    // Start the game
    ui->display_message(
        "\n===== MEMORY TIC TAC TOE ====="
    );

    ui->display_message(
        "Remember your marks! They will be hidden after placement."
    );

    game.run();


    return 0;
}
