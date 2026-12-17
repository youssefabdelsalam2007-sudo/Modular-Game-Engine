#include "WordTicTacToe.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

namespace {
    constexpr int BOARD_SIZE = 3;

    const std::array<std::pair<int, int>, 4> WORD_DIRECTIONS = {{
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    }};

    char opponent_of(char symbol) {
        return symbol == 'X' ? 'O' : 'X';
    }

    class WordSmartPlayer : public bgf::Player<char> {
    private:
        std::mt19937 rng{ std::random_device{}() };

        int positional_value(const bgf::Move<char>& move) const {
            const int rowDistance = std::abs(move.get_x() - 1);
            const int columnDistance = std::abs(move.get_y() - 1);
            return 4 - rowDistance - columnDistance;
        }

    public:
        WordSmartPlayer(std::string name, char symbol)
            : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
        }

        std::optional<bgf::Move<char>> choose_move() override {
            const auto* sourceBoard =
                dynamic_cast<const WordTicTacToeBoard*>(this->get_board_ptr());
            if (!sourceBoard || !sourceBoard->is_dictionary_loaded()) {
                return std::nullopt;
            }

            auto simulationBase = sourceBoard->clone();
            auto* simulation = dynamic_cast<WordTicTacToeBoard*>(simulationBase.get());
            if (!simulation) {
                return std::nullopt;
            }

            const char opponentSymbol = opponent_of(this->symbol);
            bgf::Player<char> selfProbe("Smart AI", this->symbol, bgf::PlayerType::AI);
            bgf::Player<char> opponentProbe("Opponent", opponentSymbol,
                                            bgf::PlayerType::HUMAN);

            const auto candidates = simulation->get_valid_moves(this->symbol);
            if (candidates.empty()) {
                return std::nullopt;
            }

            // Priority 1: take an immediate winning move whenever one exists.
            for (const auto& candidate : candidates) {
                if (!simulation->update_board(candidate)) {
                    continue;
                }
                const bool winsNow = simulation->is_win(selfProbe);
                simulation->undo_move(candidate);
                if (winsNow) {
                    return candidate;
                }
            }

            // Priority 2: avoid moves that allow the opponent to complete a word
            // immediately on the next turn. Among equally safe moves, prefer the
            // center and then choose randomly among tied candidates.
            int fewestOpponentWins = std::numeric_limits<int>::max();
            int bestPositionValue = std::numeric_limits<int>::min();
            std::vector<bgf::Move<char>> bestMoves;

            for (const auto& candidate : candidates) {
                if (!simulation->update_board(candidate)) {
                    continue;
                }

                int opponentWinningReplies = 0;
                const auto replies = simulation->get_valid_moves(opponentSymbol);
                for (const auto& reply : replies) {
                    if (!simulation->update_board(reply)) {
                        continue;
                    }

                    if (simulation->is_win(opponentProbe)) {
                        ++opponentWinningReplies;
                    }
                    simulation->undo_move(reply);
                }

                simulation->undo_move(candidate);

                const int positionValue = positional_value(candidate);
                if (opponentWinningReplies < fewestOpponentWins ||
                    (opponentWinningReplies == fewestOpponentWins &&
                     positionValue > bestPositionValue)) {
                    fewestOpponentWins = opponentWinningReplies;
                    bestPositionValue = positionValue;
                    bestMoves.clear();
                    bestMoves.push_back(candidate);
                } else if (opponentWinningReplies == fewestOpponentWins &&
                           positionValue == bestPositionValue) {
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

WordTicTacToeBoard::WordTicTacToeBoard(const std::string& dictionary_file)
    : bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK) {
    dictionary_loaded = load_dictionary(dictionary_file);
}

bool WordTicTacToeBoard::load_dictionary(const std::string& dictionary_file) {
    std::ifstream input(dictionary_file);
    if (!input.is_open()) {
        return false;
    }

    std::string word;
    while (input >> word) {
        if (word.size() != 3) {
            continue;
        }

        for (char& letter : word) {
            letter = static_cast<char>(
                std::toupper(static_cast<unsigned char>(letter)));
        }
        dictionary.insert(word);
    }

    return !dictionary.empty();
}

bool WordTicTacToeBoard::is_dictionary_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    char letter = move.get_symbol();

    if (n_moves >= BOARD_SIZE * BOARD_SIZE || !in_bounds(row, column)) {
        return false;
    }

    if (board[row][column] != BLANK ||
        !std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter)));
    board[row][column] = letter;

    // The move's symbol is the chosen letter. Turn ownership is tracked by move order.
    last_player_symbol = (n_moves % 2 == 0) ? 'X' : 'O';
    ++n_moves;
    return true;
}

bool WordTicTacToeBoard::undo_move(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    if (n_moves <= 0 || !in_bounds(row, column)) {
        return false;
    }

    const char letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (board[row][column] != letter) {
        return false;
    }

    board[row][column] = BLANK;
    --n_moves;
    last_player_symbol = (n_moves == 0)
        ? ' '
        : ((n_moves % 2 == 1) ? 'X' : 'O');
    return true;
}

std::unique_ptr<bgf::Board<char>> WordTicTacToeBoard::clone() const {
    return std::make_unique<WordTicTacToeBoard>(*this);
}

std::string WordTicTacToeBoard::get_found_word() const {
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                continue;
            }

            for (const auto& direction : WORD_DIRECTIONS) {
                const int dr = direction.first;
                const int dc = direction.second;
                const int endRow = row + 2 * dr;
                const int endColumn = column + 2 * dc;
                if (!in_bounds(endRow, endColumn)) {
                    continue;
                }

                const char middle = board[row + dr][column + dc];
                const char last = board[endRow][endColumn];
                if (middle == BLANK || last == BLANK) {
                    continue;
                }

                const std::string candidate = {
                    board[row][column], middle, last
                };
                if (is_dictionary_word(candidate)) {
                    return candidate;
                }
            }
        }
    }
    return "";
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    return last_player_symbol == player.get_symbol() &&
           !get_found_word().empty();
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == BOARD_SIZE * BOARD_SIZE && get_found_word().empty();
}

std::vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char symbol) const {
    (void)symbol;
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= BOARD_SIZE * BOARD_SIZE) {
        return moves;
    }

    moves.reserve((BOARD_SIZE * BOARD_SIZE - n_moves) * 26);
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(row, column, letter);
                }
            }
        }
    }
    return moves;
}

bool WordTicTacToeBoard::is_dictionary_loaded() const {
    return dictionary_loaded;
}

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordTicTacToeConsoleUI::setup_players() {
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
            return std::make_shared<WordSmartPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> WordTicTacToeConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int row = -1;
    int column = -1;
    char letter = ' ';

    std::cout << "\n" << player.get_name()
              << ", enter row, column, and letter (example: 1 2 A): ";

    while (true) {
        if (!(std::cin >> row >> column >> letter)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter row, column, and a letter: ";
            continue;
        }

        if (row >= 0 && row < BOARD_SIZE &&
            column >= 0 && column < BOARD_SIZE &&
            std::isalpha(static_cast<unsigned char>(letter))) {
            letter = static_cast<char>(
                std::toupper(static_cast<unsigned char>(letter)));
            break;
        }

        std::cout << "Invalid input. Row and column must be 0 to 2, and the letter A-Z: ";
    }

    return bgf::Move<char>(row, column, letter);
}

std::string WordTicTacToeGame::get_name() const {
    return "Word Tic-Tac-Toe";
}

std::string WordTicTacToeGame::get_description() const {
    return "Players place letters and try to form a valid three-letter word.";
}

std::string WordTicTacToeGame::get_rules() const {
    return
        "The board is a 3x3 grid. Players take turns placing one letter in an empty cell.\n"
        "A player may use letters already placed by either player.\n"
        "The first player whose move creates a valid three-letter dictionary word in a\n"
        "horizontal, vertical, or diagonal line wins.\n"
        "If all nine cells are filled without a valid word, the game is a draw.\n"
        "The dictionary is loaded from dic.txt. Player types: Human, Random Computer, or Smart AI.";
}

void WordTicTacToeGame::play() {
    auto ui = std::make_shared<WordTicTacToeConsoleUI>();
    auto players = ui->setup_players();
    bool keep_playing = true;

    while (keep_playing && !std::cin.eof()) {
        auto board = std::make_shared<WordTicTacToeBoard>("dic.txt");
        if (!board->is_dictionary_loaded()) {
            ui->display_message(
                "Error: dic.txt could not be opened or contains no three-letter words. "
                "Place dic.txt in the program's working directory.");
            return;
        }

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();

        const std::string foundWord = board->get_found_word();
        if (!foundWord.empty()) {
            ui->display_message("Word formed: " + foundWord);
        }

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
