#pragma once

#include "BoardGame_Framework.h"
#include "game.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

//misere tic tac toe board
class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool has_three_in_a_row(char symbol) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

//smart ai using minimax
class MisereAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    MisereAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

//console ui for misere
class MisereUI : public bgf::ConsoleUI<char> {
public:
    MisereUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

//menu plugin for misere
class MisereGame : public bgf::Game {
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
