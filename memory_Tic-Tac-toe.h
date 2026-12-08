
#pragma once

#include "BoardGame_Framework.h"

namespace bgf {

// ==========================================
// 1. MEMORY TIC TAC TOE BOARD 
// ==========================================

class MemoryTicTacToeBoard : public Board<char> {

private:

    // Check whether a player has three marks in a row
    bool has_three(char symbol) const {

        // Check rows and columns
        for (int i = 0; i < 3; i++) {

            // Check horizontal
            if (board[i][0] == symbol &&
                board[i][1] == symbol &&
                board[i][2] == symbol) {

                return true;
            }

            // Check vertical
            if (board[0][i] == symbol &&
                board[1][i] == symbol &&
                board[2][i] == symbol) {

                return true;
            }
        }

        // Check first diagonal
        if (board[0][0] == symbol &&
            board[1][1] == symbol &&
            board[2][2] == symbol) {

            return true;
        }

        // Check second diagonal
        if (board[0][2] == symbol &&
            board[1][1] == symbol &&
            board[2][0] == symbol) {

            return true;
        }

        return false;
    }


public:

    // Constructor: Create a 3x3 empty board
    MemoryTicTacToeBoard()
        : Board<char>(3, 3, ' ') {
    }


    // ======================================
    // UPDATE BOARD
    // ======================================

    bool update_board(const Move<char>& move) override {

        int row = move.get_x();
        int col = move.get_y();

        // Check boundaries
        if (!in_bounds(row, col)) {
            return false;
        }

        // Check whether the cell is occupied
        if (board[row][col] != ' ') {
            return false;
        }

        // Check whether the symbol is valid
        if (move.get_symbol() != 'X' &&
            move.get_symbol() != 'O') {

            return false;
        }

        // Place the symbol
        board[row][col] = move.get_symbol();

        // Increase move counter
        n_moves++;

        return true;
    }


    // ======================================
    // CHECK WIN
    // ======================================

    bool is_win(const Player<char>& player) const override {

        return has_three(player.get_symbol());

    }


    // ======================================
    // CHECK DRAW
    // ======================================

    bool is_draw(const Player<char>&) const override {

        return n_moves == 9 &&
               !has_three('X') &&
               !has_three('O');

    }


    // ======================================
    // HIDE MARKS FROM DISPLAY
    // ======================================

    std::vector<std::vector<char>>
    get_display_matrix() const override {

        // Copy the actual board
        auto display = board;

        // Hide occupied cells
        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                if (display[i][j] == 'X' ||
                    display[i][j] == 'O') {

                    display[i][j] = '?';
                }
            }
        }

        return display;
    }


    // ======================================
    // GET VALID MOVES FOR RANDOM PLAYER
    // ======================================

    std::vector<Move<char>>
    get_valid_moves(char symbol) const override {

        std::vector<Move<char>> moves;

        for (int i = 0; i < 3; i++) {

            for (int j = 0; j < 3; j++) {

                // Find empty cells
                if (board[i][j] == ' ') {

                    moves.push_back(
                        Move<char>(i, j, symbol)
                    );

                }
            }
        }

        return moves;
    }

};


// ==========================================
// 2. MEMORY TIC TAC TOE UI
// ==========================================

class MemoryTicTacToeUI : public ConsoleUI<char> {

public:

    MemoryTicTacToeUI()
        : ConsoleUI<char>(3) {
    }


    // ======================================
    // SETUP PLAYERS
    // ======================================

    std::array<std::shared_ptr<Player<char>>, 2>
    setup_players() override {

        std::array<std::shared_ptr<Player<char>>, 2> players;

        char symbols[2] = { 'X', 'O' };

        for (int i = 0; i < 2; i++) {

            std::string label =
                "Player " + std::to_string(i + 1);

            // Get player name
            std::string name = prompt_player_name(label);

            PlayerType type;

            // Get player type
            do {

                type = prompt_player_type(label);

                if (type == PlayerType::AI) {

                    display_message(
                        "Smart AI is not implemented yet. "
                        "Choose Human or Random."
                    );

                }

            } while (type == PlayerType::AI);


            // Create Random Computer
            if (type == PlayerType::RANDOM) {

                players[i] =
                    std::make_shared<RandomPlayer<char>>(
                        name, symbols[i]
                    );

            }

            // Create Human Player
            else {

                players[i] =
                    std::make_shared<Player<char>>(
                        name,
                        symbols[i],
                        PlayerType::HUMAN
                    );

            }
        }

        return players;
    }


    // ======================================
    // GET HUMAN MOVE
    // ======================================

    std::optional<Move<char>>
    get_human_move(const Player<char>& player) override {

        int row, col;

        std::cout << player.get_name()
                  << " (" << player.get_symbol() << ")"
                  << ", enter row and column: ";

        // Read user input
        if (!(std::cin >> row >> col)) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            return std::nullopt;
        }

        // Return the selected move
        return Move<char>(
            row,
            col,
            player.get_symbol()
        );
    }

};

} // namespace bgf
