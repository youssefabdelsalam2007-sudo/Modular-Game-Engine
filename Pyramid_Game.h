
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <limits>

#include "BoardGame_Framework.h"

using namespace std;

// ================= Pyramid Board =================

class PyramidBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '#';

public:

    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>&) const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


// ================= Pyramid UI =================

class PyramidUI : public bgf::ConsoleUI<char>
{
private:

    bgf::PlayerType get_supported_player_type(const string& label);

    shared_ptr<bgf::Player<char>> create_player(
        const string& name,
        char symbol,
        bgf::PlayerType type);

public:

    PyramidUI();

    array<shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};
