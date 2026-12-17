#include "FiveByFiveTicTacToe.h"

#include <array>
#include <iostream>
#include <limits>
#include <utility>

namespace {
    constexpr int BOARD_SIZE = 5;
    constexpr int REQUIRED_MOVES = 24;
}

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK) {
}

char FiveByFiveBoard::opponent_of(char symbol) {
    return symbol == 'X' ? 'O' : 'X';
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    // The rules stop after 24 moves, leaving exactly one empty cell.
    if (n_moves >= REQUIRED_MOVES || !in_bounds(row, column)) {
        return false;
    }

    if (board[row][column] != BLANK || (symbol != 'X' && symbol != 'O')) {
        return false;
    }

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    // Each distinct 3-cell window is counted. Therefore, four consecutive
    // marks contain two overlapping sequences, and five contain three.
    const std::array<std::pair<int, int>, 4> directions = {{
        {0, 1},   // horizontal
        {1, 0},   // vertical
        {1, 1},   // diagonal down-right
        {1, -1}   // diagonal down-left
    }};

    int total = 0;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != symbol) {
                continue;
            }

            for (const auto& direction : directions) {
                const int dr = direction.first;
                const int dc = direction.second;
                const int end_row = row + 2 * dr;
                const int end_column = column + 2 * dc;

                if (!in_bounds(end_row, end_column)) {
                    continue;
                }

                if (board[row + dr][column + dc] == symbol &&
                    board[end_row][end_column] == symbol) {
                    ++total;
                }
            }
        }
    }

    return total;
}

int FiveByFiveBoard::get_score(char symbol) const {
    return count_three_in_a_row(symbol);
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != REQUIRED_MOVES) {
        return false;
    }

    const char symbol = player.get_symbol();
    return get_score(symbol) > get_score(opponent_of(symbol));
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != REQUIRED_MOVES) {
        return false;
    }

    const char symbol = player.get_symbol();
    return get_score(symbol) < get_score(opponent_of(symbol));
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != REQUIRED_MOVES) {
        return false;
    }

    const char symbol = player.get_symbol();
    return get_score(symbol) == get_score(opponent_of(symbol));
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (n_moves >= REQUIRED_MOVES) {
        return moves;
    }

    moves.reserve(REQUIRED_MOVES - n_moves + 1);

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }

    return moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        const std::string name = prompt_player_name(label);
        int choice = 1;

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row = -1;
    int column = -1;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";

    while (!(std::cin >> row >> column) ||
           row < 0 || row >= BOARD_SIZE ||
           column < 0 || column >= BOARD_SIZE) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}

std::string FiveByFiveTicTacToeGame::get_name() const {
    return "5x5 Tic-Tac-Toe";
}

std::string FiveByFiveTicTacToeGame::get_description() const {
    return "A 5x5 game where players compete to create the most three-in-a-row sequences.";
}

std::string FiveByFiveTicTacToeGame::get_rules() const {
    return
        "The board is a 5x5 grid. Players take turns placing X or O in an empty cell.\n"
        "The game ends after 24 moves, leaving one cell empty.\n"
        "At the end, every consecutive group of three equal marks is counted in rows,\n"
        "columns, and both diagonal directions. Overlapping groups are counted separately.\n"
        "The player with the higher score wins. Equal scores result in a draw.\n"
        "Player types: Human or Random Computer.";
}

void FiveByFiveTicTacToeGame::play() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto players = ui->setup_players();

    bool keep_playing = true;

    while (keep_playing && !std::cin.eof()) {
        auto board = std::make_shared<FiveByFiveBoard>();
        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();

        std::cout << "\nFinal three-in-a-row scores:\n"
                  << "X: " << board->get_score('X') << "\n"
                  << "O: " << board->get_score('O') << "\n";

        if (std::cin.eof()) {
            break;
        }

        std::cout << "\nPlay again with the same players? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin >> std::ws, answer)) {
            break;
        }

        keep_playing = !answer.empty() &&
            (answer[0] == 'y' || answer[0] == 'Y');
    }
}
