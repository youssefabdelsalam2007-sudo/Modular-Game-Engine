
#pragma once
#include "Game.h"

class NumericalTicTacToeGame : public bgf::Game {
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
