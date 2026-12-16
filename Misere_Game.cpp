#include "Misere_Game.h"
#include <algorithm>
#include <climits>
#include <iostream>
#include <memory>

//initialize empty 3x3 board
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

//check three in a row
bool MisereBoard::has_three_in_a_row(char s) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

//place mark on board
bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

//undo last move
bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

//never win directly
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

//lose on three in row
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

//draw when board full
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

//clone current board
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

//list all empty cells
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

//initialize ai player
MisereAIPlayer::MisereAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

//get opponent symbol
char MisereAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

//alpha beta minimax search
int MisereAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> ai_player(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_player("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);



    //check terminal game states
    if (sim_board.is_lose(ai_player)) return depth - 10;
    if (sim_board.is_lose(opp_player)) return 10 - depth;
    if (sim_board.is_draw(ai_player)) return 0;



    //maximize ai score and minimize
    if (is_maximizing) {
        int best = INT_MIN;
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false, alpha, beta);
            sim_board.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = INT_MAX;
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true, alpha, beta);
            sim_board.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

//pick best ai move
std::optional<bgf::Move<char>> MisereAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = INT_MIN;
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int alpha = INT_MIN;
    int beta = INT_MAX;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false, alpha, beta);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

// initialize console ui
MisereUI::MisereUI()
    : bgf::ConsoleUI<char>(3) {
}

// setup both players
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const std::array<char, 2> symbols = {'X', 'O'};
    const std::array<std::string, 2> labels = {"Player X", "Player O"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<MisereAIPlayer>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

// read player move input
std::optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// return game name
std::string MisereGame::get_name() const {
    return "Misere Tic-Tac-Toe (3x3)";
}

// return game description
std::string MisereGame::get_description() const {
    return "Inverse 3x3 Tic-Tac-Toe: force your opponent to get three in a row.";
}

// return game rules
std::string MisereGame::get_rules() const {
    return
        "Played on a 3x3 grid. Players take turns placing X or O in an empty cell (row and col 0-2).\n"
        "You lose if you complete 3 of your own marks in a row, column, or diagonal.\n"
        "If all 9 cells fill up without anyone making 3 in a row, the game is a draw.";
}

// run misere game loop
void MisereGame::play() {
    auto ui = std::make_shared<MisereUI>();
    auto players = ui->setup_players();

    bool keep_playing = true;
    while (keep_playing && !std::cin.eof()) {
        auto board = std::make_shared<MisereBoard>();
        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();

        if (std::cin.eof()) {
            break;
        }

        std::cout << "\nPlay again with the same players? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin >> std::ws, answer)) {
            break;
        }

        keep_playing = !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y');
    }
}
