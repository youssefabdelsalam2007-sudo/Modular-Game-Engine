#pragma once

#include "Game.h"
#include "memory_Tic-Tac-toe.h"

// Adapter that makes Memory Tic-Tac-Toe available to the shared menu.
class MemoryTicTacToeGame : public bgf::Game
{
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
