#pragma once
#include <array>
#include <memory>
#include <optional>
#include "BoardGame_Framework.h"

class NumBoard : public bgf::Board<int>
{
private:
    static constexpr int BLANK = 0;
    int last_x = -1;
    int last_y = -1;

public:
    NumBoard();

    bool update_board(const bgf::Move<int> &move) override;
    bool ChecSum(int x, int y) const;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;
};

class NumericalUI : public bgf::ConsoleUI<int>
{
public:
    NumericalUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    std::optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int> &player) override;
};