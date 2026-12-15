#include "FourInARow_Game.h"
#include "SmartAI_Player.h"
#include <cctype>
#include <iostream>
#include <limits>

namespace bgf {

FourInARowBoard::FourInARowBoard(char blank)
    : Board<char>(6, 7, blank), blank_char(blank) {}

int FourInARowBoard::find_available_row(int col) const {
    if (col < 0 || col >= columns) {
        return -1;
    }
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == blank_char) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::has_four_in_a_row(char sym) const {
    char target = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));

    // Horizontal
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == target &&
                board[r][c + 1] == target &&
                board[r][c + 2] == target &&
                board[r][c + 3] == target) {
                return true;
            }
        }
    }

    // Vertical
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == target &&
                board[r + 1][c] == target &&
                board[r + 2][c] == target &&
                board[r + 3][c] == target) {
                return true;
            }
        }
    }

    // Diagonal down-right (\)
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == target &&
                board[r + 1][c + 1] == target &&
                board[r + 2][c + 2] == target &&
                board[r + 3][c + 3] == target) {
                return true;
            }
        }
    }

    // Diagonal up-right (/)
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == target &&
                board[r - 1][c + 1] == target &&
                board[r - 2][c + 2] == target &&
                board[r - 3][c + 3] == target) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    int row = find_available_row(col);
    if (row == -1 || sym == blank_char || sym == '\0') {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    return has_four_in_a_row(player.get_symbol());
}

bool FourInARowBoard::is_lose(const Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));
    char opp = (sym == 'X') ? 'O' : 'X';
    return has_four_in_a_row(opp);
}

bool FourInARowBoard::is_draw(const Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }
    return !is_win(player) && !is_lose(player);
}

std::vector<Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        int r = find_available_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}

FourInARowUI::FourInARowUI(int width) : ConsoleUI<char>(width) {}

std::array<std::shared_ptr<Player<char>>, 2> FourInARowUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const std::array<char, 2> symbols = {'X', 'O'};
    const std::array<std::string, 2> labels = {"Player 1 (X)", "Player 2 (O)"};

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
        } else {players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }

    return players;
}

    std::optional<Move<char>> FourInARowUI::get_human_move(const Player<char>& player) {
    int col = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter column (0 to 6): ";

    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    int dummy_row = 0;
    return Move<char>(dummy_row, col, player.get_symbol());
}

} // namespace bgf
