#include "FiveByFiveTicTacToe.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

namespace {
    constexpr int BOARD_SIZE = 5;
    constexpr int REQUIRED_MOVES = 24;
    constexpr int SEARCH_DEPTH = 4;

    using Matrix = std::array<std::array<char, BOARD_SIZE>, BOARD_SIZE>;

    char opponent_of(char symbol) {
        return symbol == 'X' ? 'O' : 'X';
    }

    bool in_bounds(int row, int column) {
        return row >= 0 && row < BOARD_SIZE &&
               column >= 0 && column < BOARD_SIZE;
    }

    int count_three_in_a_row(const Matrix& position, char symbol) {
        const std::array<std::pair<int, int>, 4> directions = {{
            {0, 1}, {1, 0}, {1, 1}, {1, -1}
        }};

        int total = 0;
        for (int row = 0; row < BOARD_SIZE; ++row) {
            for (int column = 0; column < BOARD_SIZE; ++column) {
                if (position[row][column] != symbol) {
                    continue;
                }

                for (const auto& direction : directions) {
                    const int endRow = row + 2 * direction.first;
                    const int endColumn = column + 2 * direction.second;
                    if (!in_bounds(endRow, endColumn)) {
                        continue;
                    }

                    if (position[row + direction.first][column + direction.second] == symbol &&
                        position[endRow][endColumn] == symbol) {
                        ++total;
                    }
                }
            }
        }
        return total;
    }

    // Positive values favor X; negative values favor O.
    // Completed sequences matter most, while incomplete sequences estimate future potential.
    int evaluate_position(const Matrix& position, char aiSymbol, bool finalPosition) {
        const char opponent = opponent_of(aiSymbol);

        if (finalPosition) {
            return 1000 * (count_three_in_a_row(position, aiSymbol) -
                            count_three_in_a_row(position, opponent));
        }

        const std::array<std::pair<int, int>, 4> directions = {{
            {0, 1}, {1, 0}, {1, 1}, {1, -1}
        }};

        int score = 0;
        for (int row = 0; row < BOARD_SIZE; ++row) {
            for (int column = 0; column < BOARD_SIZE; ++column) {
                for (const auto& direction : directions) {
                    const int endRow = row + 2 * direction.first;
                    const int endColumn = column + 2 * direction.second;
                    if (!in_bounds(endRow, endColumn)) {
                        continue;
                    }

                    int aiCount = 0;
                    int opponentCount = 0;
                    int emptyCount = 0;

                    for (int step = 0; step < 3; ++step) {
                        const char cell = position[row + step * direction.first]
                                                 [column + step * direction.second];
                        if (cell == aiSymbol) {
                            ++aiCount;
                        } else if (cell == opponent) {
                            ++opponentCount;
                        } else {
                            ++emptyCount;
                        }
                    }

                    // A line containing both symbols can never score for either player.
                    if (aiCount > 0 && opponentCount > 0) {
                        continue;
                    }

                    if (aiCount == 3) score += 100;
                    else if (opponentCount == 3) score -= 100;
                    else if (aiCount == 2 && emptyCount == 1) score += 12;
                    else if (opponentCount == 2 && emptyCount == 1) score -= 12;
                    else if (aiCount == 1 && emptyCount == 2) score += 2;
                    else if (opponentCount == 1 && emptyCount == 2) score -= 2;
                }
            }
        }

        return score;
    }

    int minimax(Matrix& position,
                int movesPlayed,
                int depth,
                bool maximizing,
                char aiSymbol,
                int alpha,
                int beta) {
        const bool finalPosition = movesPlayed >= REQUIRED_MOVES;
        if (depth == 0 || finalPosition) {
            return evaluate_position(position, aiSymbol, finalPosition);
        }

        const char currentSymbol = maximizing ? aiSymbol : opponent_of(aiSymbol);
        int bestScore = maximizing
            ? std::numeric_limits<int>::min()
            : std::numeric_limits<int>::max();
        bool foundMove = false;

        // Visit central cells first to improve pruning and provide sensible early-game play.
        std::vector<std::pair<int, int>> cells;
        for (int row = 0; row < BOARD_SIZE; ++row) {
            for (int column = 0; column < BOARD_SIZE; ++column) {
                if (position[row][column] == ' ') {
                    cells.emplace_back(row, column);
                }
            }
        }
        std::sort(cells.begin(), cells.end(), [](const auto& left, const auto& right) {
            const int leftDistance = std::abs(left.first - 2) + std::abs(left.second - 2);
            const int rightDistance = std::abs(right.first - 2) + std::abs(right.second - 2);
            return leftDistance < rightDistance;
        });

        for (const auto& cell : cells) {
            foundMove = true;
            position[cell.first][cell.second] = currentSymbol;
            const int score = minimax(position, movesPlayed + 1, depth - 1,
                                      !maximizing, aiSymbol, alpha, beta);
            position[cell.first][cell.second] = ' ';

            if (maximizing) {
                bestScore = std::max(bestScore, score);
                alpha = std::max(alpha, bestScore);
            } else {
                bestScore = std::min(bestScore, score);
                beta = std::min(beta, bestScore);
            }

            if (beta <= alpha) {
                break;
            }
        }

        return foundMove ? bestScore : evaluate_position(position, aiSymbol, false);
    }

    class FiveByFiveSmartPlayer : public bgf::Player<char> {
    private:
        std::mt19937 rng{ std::random_device{}() };

    public:
        FiveByFiveSmartPlayer(std::string name, char symbol)
            : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
        }

        std::optional<bgf::Move<char>> choose_move() override {
            const auto* sourceBoard =
                dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
            if (!sourceBoard || sourceBoard->get_n_moves() >= REQUIRED_MOVES) {
                return std::nullopt;
            }

            Matrix position{};
            const auto& sourceMatrix = sourceBoard->get_board_matrix();
            for (int row = 0; row < BOARD_SIZE; ++row) {
                for (int column = 0; column < BOARD_SIZE; ++column) {
                    position[row][column] = sourceMatrix[row][column];
                }
            }

            const int movesPlayed = sourceBoard->get_n_moves();
            const int remainingMoves = REQUIRED_MOVES - movesPlayed;
            const int depth = std::min(SEARCH_DEPTH, remainingMoves);

            int bestScore = std::numeric_limits<int>::min();
            std::vector<bgf::Move<char>> bestMoves;
            std::vector<std::pair<int, int>> cells;
            for (int row = 0; row < BOARD_SIZE; ++row) {
                for (int column = 0; column < BOARD_SIZE; ++column) {
                    if (position[row][column] == ' ') {
                        cells.emplace_back(row, column);
                    }
                }
            }
            std::sort(cells.begin(), cells.end(), [](const auto& left, const auto& right) {
                const int leftDistance = std::abs(left.first - 2) + std::abs(left.second - 2);
                const int rightDistance = std::abs(right.first - 2) + std::abs(right.second - 2);
                return leftDistance < rightDistance;
            });

            for (const auto& cell : cells) {
                position[cell.first][cell.second] = this->symbol;
                const int score = minimax(position, movesPlayed + 1, depth - 1,
                                          false, this->symbol,
                                          std::numeric_limits<int>::min(),
                                          std::numeric_limits<int>::max());
                position[cell.first][cell.second] = ' ';

                const bgf::Move<char> candidate(cell.first, cell.second, this->symbol);
                if (score > bestScore) {
                    bestScore = score;
                    bestMoves.clear();
                    bestMoves.push_back(candidate);
                } else if (score == bestScore) {
                    bestMoves.push_back(candidate);
                }
            }

            if (bestMoves.empty()) {
                return std::nullopt;
            }

            std::uniform_int_distribution<std::size_t> pick(0, bestMoves.size() - 1);
            return bestMoves[pick(rng)];
        }
    };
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
    const std::array<std::pair<int, int>, 4> directions = {{
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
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
                const int endRow = row + 2 * dr;
                const int endColumn = column + 2 * dc;

                if (!in_bounds(endRow, endColumn)) {
                    continue;
                }

                if (board[row + dr][column + dc] == symbol &&
                    board[endRow][endColumn] == symbol) {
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
                  << "2. Random Computer\n"
                  << "3. Smart AI\n> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (choice == 3) {
            return std::make_shared<FiveByFiveSmartPlayer>(name, symbol);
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
        "Player types: Human, Random Computer, or Smart AI.";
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
