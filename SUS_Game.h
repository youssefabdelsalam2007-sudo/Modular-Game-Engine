#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace bgf {

    class SUSBoard : public Board<char> {
    private:
        char blank_char;
        mutable std::array<int, 2> scores{{0, 0}};

        int count_sus_sequences(char sym) const;
        int score_for_symbol(char sym) const;

    public:
        explicit SUSBoard(char blank = '.');

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_lose(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;

        std::unique_ptr<Board<char>> clone() const override {
            return std::make_unique<SUSBoard>(*this);
        }

        int get_score(char sym) const;
    };

    class SUSUI : public ConsoleUI<char> {
    public:
        explicit SUSUI(int width = 3);

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

} // namespace bgf
