#include "SmartAI_Player.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include <algorithm>
#include <cctype>
#include <limits>
#include <vector>

namespace bgf {

namespace {

char to_upper_char(char c) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

// Counts "S-U-S" sequences on a 3x3 board for SUS evaluation
int count_sus_sequences(const std::vector<std::vector<char>>& mat) {
    if (mat.size() < 3 || mat[0].size() < 3) return 0;

    int count = 0;

    // Rows
    for (int r = 0; r < 3; ++r) {
        if (mat[r][0] == 'S' && mat[r][1] == 'U' && mat[r][2] == 'S') {
            ++count;
        }
    }

    // Columns
    for (int c = 0; c < 3; ++c) {
        if (mat[0][c] == 'S' && mat[1][c] == 'U' && mat[2][c] == 'S') {
            ++count;
        }
    }

    // Main diagonal
    if (mat[0][0] == 'S' && mat[1][1] == 'U' && mat[2][2] == 'S') {
        ++count;
    }

    // Anti-diagonal
    if (mat[0][2] == 'S' && mat[1][1] == 'U' && mat[2][0] == 'S') {
        ++count;
    }

    return count;
}

// Scores a 4-cell window in Four-in-a-row
int score_window_four(const std::vector<char>& window, char ai_sym, char opp_sym) {
    int ai_count = 0;
    int opp_count = 0;

    for (char cell : window) {
        if (cell == ai_sym) ++ai_count;
        else if (cell == opp_sym) ++opp_count;
    }

    if (ai_count == 4) return 100000;
    if (opp_count == 4) return -100000;
    if (ai_count > 0 && opp_count > 0) return 0; // Blocked window

    if (ai_count == 3) return 100;
    if (ai_count == 2) return 10;

    if (opp_count == 3) return -120;
    if (opp_count == 2) return -12;

    return 0;
}

// Heuristic evaluation for Four-in-a-row (6x7)
int evaluate_four_in_a_row(const Board<char>& b, char ai_sym, char opp_sym) {
    const auto& mat = b.get_board_matrix();
    int rows = b.get_rows();
    int cols = b.get_columns();
    int score = 0;

    // Center column preference
    int center_col = cols / 2;
    int center_ai = 0;
    for (int r = 0; r < rows; ++r) {
        if (mat[r][center_col] == ai_sym) ++center_ai;
    }
    score += center_ai * 6;

    // Horizontal windows
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            std::vector<char> w = {mat[r][c], mat[r][c + 1], mat[r][c + 2], mat[r][c + 3]};
            score += score_window_four(w, ai_sym, opp_sym);
        }
    }

    // Vertical windows
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::vector<char> w = {mat[r][c], mat[r + 1][c], mat[r + 2][c], mat[r + 3][c]};
            score += score_window_four(w, ai_sym, opp_sym);
        }
    }

    // Diagonal down-right (\)
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            std::vector<char> w = {mat[r][c], mat[r + 1][c + 1], mat[r + 2][c + 2], mat[r + 3][c + 3]};
            score += score_window_four(w, ai_sym, opp_sym);
        }
    }

    // Diagonal up-right (/)
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            std::vector<char> w = {mat[r][c], mat[r - 1][c + 1], mat[r - 2][c + 2], mat[r - 3][c + 3]};
            score += score_window_four(w, ai_sym, opp_sym);
        }
    }

    return score;
}

} // namespace

SmartAIPlayer::SmartAIPlayer(std::string name, char symbol, int depth)
    : Player<char>(std::move(name), to_upper_char(symbol), PlayerType::AI),
      max_depth(depth) {
    char s = this->get_symbol();
    if (dynamic_cast<const SUSBoard*>(this->get_board_ptr()) != nullptr) {
        opponent_symbol = (s == 'S') ? 'U' : 'S';
    } else {
        opponent_symbol = (s == 'X') ? 'O' : 'X';
    }
}

int SmartAIPlayer::evaluate_board(Board<char>& b, bool maximizing) const {
    char ai_sym = this->get_symbol();
    char opp = opponent_symbol;

    if (dynamic_cast<SUSBoard*>(&b) != nullptr) {
        int sus_count = count_sus_sequences(b.get_board_matrix());
        // In SUS, AI maximizes sequences if its role favors maximizing S-U-S
        return maximizing ? (sus_count *100) : (-sus_count * 100);
    }

    if (dynamic_cast<FourInARowBoard*>(&b) != nullptr) {
        return evaluate_four_in_a_row(b, ai_sym, opp);
    }

    return 0;
}

int SmartAIPlayer::minimax(Board<char>& b, int depth, int alpha, int beta, bool maximizing) {
    char ai_sym = this->get_symbol();
    char opp = opponent_symbol;
    char turn_sym = maximizing ? ai_sym : opp;

    Player<char> ai_probe("AI", ai_sym, PlayerType::AI);
    if (b.is_win(ai_probe)) {
        return 100000 + depth;
    }
    if (b.is_lose(ai_probe)) {
        return -100000 - depth;
    }
    if (b.is_draw(ai_probe) || depth == 0) {
        return evaluate_board(b, maximizing);
    }

    std::vector<Move<char>> moves = b.get_valid_moves(turn_sym);
    if (moves.empty()) {
        return evaluate_board(b, maximizing);
    }

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            std::unique_ptr<Board<char>> copy = b.clone();
            if (!copy) break;
            if (!copy->update_board(m)) continue;

            int val = minimax(*copy, depth - 1, alpha, beta, false);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break; // Alpha-Beta pruning
        }
        return (best == std::numeric_limits<int>::min()) ? evaluate_board(b, true) : best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            std::unique_ptr<Board<char>> copy = b.clone();
            if (!copy) break;
            if (!copy->update_board(m)) continue;

            int val = minimax(*copy, depth - 1, alpha, beta, true);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break; // Alpha-Beta pruning
        }
        return (best == std::numeric_limits<int>::max()) ? evaluate_board(b, false) : best;
    }
}

std::optional<Move<char>> SmartAIPlayer::choose_move() {
    const Board<char>* current = this->get_board_ptr();
    if (!current) return std::nullopt;

    char ai_sym = this->get_symbol();
    if (dynamic_cast<const SUSBoard*>(current) != nullptr) {
        opponent_symbol = (ai_sym == 'S') ? 'U' : 'S';
    } else {
        opponent_symbol = (ai_sym == 'X') ? 'O' : 'X';
    }

    std::vector<Move<char>> moves = current->get_valid_moves(ai_sym);
    if (moves.empty()) return std::nullopt;

    bool is_sus = (dynamic_cast<const SUSBoard*>(current) != nullptr);
    int search_depth = is_sus ? 9 : max_depth;

    int best_score = std::numeric_limits<int>::min();
    Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        std::unique_ptr<Board<char>> copy = current->clone();
        if (!copy) {
            return moves.front();
        }
        if (!copy->update_board(m)) continue;

        int score = minimax(*copy, search_depth - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(),
                            false);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

} // namespace bgf
