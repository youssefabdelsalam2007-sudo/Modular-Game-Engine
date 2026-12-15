#include "MemoryTicTacToeGame.h"

#include <iostream>
#include <memory>
#include <string>

std::string MemoryTicTacToeGame::get_name() const
{
    return "Memory Tic-Tac-Toe";
}

std::string MemoryTicTacToeGame::get_description() const
{
    return "Classic 3x3 Tic-Tac-Toe with played marks hidden as question marks.";
}

std::string MemoryTicTacToeGame::get_rules() const
{
    return
        "The board is 3 x 3. Player 1 uses X and Player 2 uses O.\n"
        "Players take turns entering a row and column, both from 0 to 2.\n"
        "After each move, all occupied cells are hidden as question marks.\n"
        "Remember the positions of your own marks and your opponent's marks.\n"
        "\n"
        "Win: place three of your symbols in a row, column, or diagonal.\n"
        "Draw: all nine cells are filled without a winner.\n"
        "Player types: Human or Random Computer. Smart AI is not implemented.";
}

void MemoryTicTacToeGame::play()
{
    auto ui = std::make_shared<bgf::MemoryTicTacToeUI>();
    auto players = ui->setup_players();

    bool keep_playing = true;
    while (keep_playing && !std::cin.eof())
    {
        auto board = std::make_shared<bgf::MemoryTicTacToeBoard>();
        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();

        if (std::cin.eof())
            break;

        std::cout << "\nPlay again with the same players? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin >> std::ws, answer))
            break;

        keep_playing = !answer.empty() &&
            (answer[0] == 'y' || answer[0] == 'Y');
    }
}
