#pragma once

#include "BoardGame_Framework.h"
#include <string>

namespace bgf {

    class SmartAIPlayer : public Player<char> {
    private:
        char opponent_symbol;
        int max_depth;

        int evaluate_board(Board<char>& b, bool maximizing) const;
        int minimax(Board<char>& b, int depth, int alpha, int beta, bool maximizing);

    public:
        SmartAIPlayer(std::string name, char symbol, int depth = 5);

        std::optional<Move<char>> choose_move() override;
    };

} // namespace bgf