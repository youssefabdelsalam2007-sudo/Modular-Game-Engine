#pragma once

#include "BoardGame_Framework.h"
#include "Game.h"

#include <array>
#include <memory>
#include <string>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int count_three_in_a_row(char symbol) const;
    static char opponent_of(char symbol);

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};

class FiveByFiveTicTacToeGame : public bgf::Game {
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
