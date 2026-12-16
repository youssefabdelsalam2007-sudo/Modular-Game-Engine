#pragma once

#include "BoardGame_Framework.h"

#include <algorithm>
#include <array>
#include <deque>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace bgf;

class InfinityBoard : public Board<char> {
public:
    using Pos = std::pair<int, int>;

private:
    static constexpr char BLANK = ' ';

    std::deque<Pos> x_cells;
    std::deque<Pos> o_cells;

    struct Record {
        char symbol;
        int x, y;
        std::optional<Pos> removed;
    };
    std::vector<Record> history;

    static bool is_valid_symbol(char s);
    std::deque<Pos>& cells_of(char s);
    const std::deque<Pos>& cells_of(char s) const;

public:
    InfinityBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;

    bool has_line(char s) const;

    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    std::vector<Pos> cells_in_order(char symbol) const;
    std::optional<Pos> oldest_cell(char symbol) const;
};

class InfinityAIPlayer : public Player<char> {
private:
    static constexpr int MAX_DEPTH = 6;

    static int evaluate(const InfinityBoard& b, char me);
    static int minimax(InfinityBoard& b, char me, char turn, int depth);

public:
    InfinityAIPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};

class InfinityUI : public ConsoleUI<char> {
public:
    InfinityUI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};
