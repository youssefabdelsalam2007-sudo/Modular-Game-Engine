#include "SUS_Game.h"
#include "SmartAI_Player.h"
#include <cctype>
#include <iostream>
#include <limits>

namespace bgf {

SUSBoard::SUSBoard(char blank) : Board<char>(3, 3, blank), blank_char(blank) {}

int SUSBoard::count_sus_sequences(char sym) const {
    int count = 0;

    // Rows
    for (int r = 0; r < rows; ++r) {
        if (board[r][0] == sym && board[r][1] == 'U' && board[r][2] == sym) {
            ++count;
        }
    }

    // Columns
    for (int c = 0; c < columns; ++c) {
        if (board[0][c] == sym && board[1][c] == 'U' && board[2][c] == sym) {
            ++count;
        }
    }

    // Main diagonal
    if (board[0][0] == sym && board[1][1] == 'U' && board[2][2] == sym) {
        ++count;
    }

    // Anti-diagonal
    if (board[0][2] == sym && board[1][1] == 'U' && board[2][0] == sym) {
        ++count;
    }

    return count;
}

int SUSBoard::score_for_symbol(char sym) const {
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
    return count_sus_sequences(upper);
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != blank_char) {
        return false;
    }
    if (letter != 'S' && letter != 'U') {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    int my_score = score_for_symbol(player.get_symbol());
    int p1_score = score_for_symbol('S');
    int p2_score = score_for_symbol('U');
    int other_score = (my_score == p1_score) ? p2_score : p1_score;
    return my_score > other_score;
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    int my_score = score_for_symbol(player.get_symbol());
    int p1_score = score_for_symbol('S');
    int p2_score = score_for_symbol('U');
    int other_score = (my_score == p1_score) ? p2_score : p1_score;
    return my_score < other_score;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    (void)player;
    if (n_moves < rows * columns) {
        return false;
    }
    return score_for_symbol('S') == score_for_symbol('U');
}

std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    if (upper != 'S' && upper != 'U') {
        upper = 'S';
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == blank_char) {
                moves.emplace_back(i, j, upper);
            }
        }
    }
    return moves;
}

int SUSBoard::get_score(char sym) const {
    return score_for_symbol(sym);
}

SUSUI::SUSUI(int width) : ConsoleUI<char>(width) {}

std::array<std::shared_ptr<Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const std::array<char, 2> symbols = {'S', 'U'};
    const std::array<std::string, 2> labels = {"Player 1 (S)", "Player 2 (U)"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        if (name.empty()) {
            name = labels[i];
        }
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::AI) {
            players[i] = std::make_shared<SmartAIPlayer>(name, symbols[i]);
        } else if (type == PlayerType::RANDOM) {
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<Move<char>> SUSUI::get_human_move(const Player<char>& player) {
    int x = -1;
    int y = -1;
    char ch = player.get_symbol();

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(x, y, ch);
}

} // namespace bgf
