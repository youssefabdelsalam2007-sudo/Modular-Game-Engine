#pragma once

#include "BoardGame_Framework.h"
#include "game.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// diamond tic tac toe board
class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool has_line_in_dir(char symbol, int dir, int target_len) const;
    bool has_win_symbol(char symbol) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// smart ai for diamond
class DiamondAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int evaluate_symbol(const bgf::Board<char>& sim_board, char sym, char opp) const;
    int evaluate(const bgf::Board<char>& sim_board) const;
    std::vector<bgf::Move<char>> order_moves(const bgf::Board<char>& sim_board, char sym) const;
    int minimax(bgf::Board<char>& sim_board, int depth, int max_depth, bool is_maximizing, int alpha, int beta) const;

public:
    DiamondAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

// console ui for diamond
class DiamondUI : public bgf::ConsoleUI<char> {
public:
    DiamondUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// menu plugin for diamond
class DiamondGame : public bgf::Game {
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
