#include "Diamond_Game.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>
#include <memory>

namespace {
    //Horizontal, vertical, main diagonal, anti-diagonal
    constexpr int DX[4] = { 0, 1, 1, 1 };
    constexpr int DY[4] = { 1, 0, 1, -1 };
}

//initialize empty 5x5 board
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

//check line in one direction
bool DiamondBoard::has_line_in_dir(char symbol, int dir, int target_len) const {
    const int dx = DX[dir];
    const int dy = DY[dir];

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;

            int end_r = r + (target_len - 1) * dx;
            int end_c = c + (target_len - 1) * dy;
            if (!in_bounds(end_r, end_c)) continue;

            bool match = true;
            for (int k = 1; k < target_len; ++k) {
                if (board[r + k * dx][c + k * dy] != symbol) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
    }
    return false;
}

//check win in two directions
bool DiamondBoard::has_win_symbol(char symbol) const {
    bool has3[4] = {false, false, false, false};
    bool has4[4] = {false, false, false, false};

    for (int d = 0; d < 4; ++d) {
        has3[d] = has_line_in_dir(symbol, d, 3);
        has4[d] = has_line_in_dir(symbol, d, 4);
    }

    for (int d1 = 0; d1 < 4; ++d1) {
        if (!has3[d1]) continue;
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has4[d2]) {
                return true;
            }
        }
    }
    return false;
}

//place mark on board
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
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
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

//check if player won
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_win_symbol(player.get_symbol());
}

//draw when board full
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 25 && !has_win_symbol('X') && !has_win_symbol('O');
}

//clone current board
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

//list all empty cells
std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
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
DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

//get opponent symbol
char DiamondAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

//score unblocked lines
int DiamondAIPlayer::evaluate_symbol(const bgf::Board<char>& sim_board, char sym, char opp) const {
    const auto& mat = sim_board.get_board_matrix();
    int best3[4] = {0, 0, 0, 0};
    int best4[4] = {0, 0, 0, 0};
    int total = 0;

    for (int d = 0; d < 4; ++d) {
        const int dx = DX[d];
        const int dy = DY[d];

        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (sim_board.in_bounds(r + 2 * dx, c + 2 * dy)) {
                    int cnt = 0;
                    bool blocked = false;
                    for (int k = 0; k < 3; ++k) {
                        char cell = mat[r + k * dx][c + k * dy];
                        if (cell == opp) { blocked = true; break; }
                        if (cell == sym) ++cnt;
                    }
                    if (!blocked) {
                        best3[d] = std::max(best3[d], cnt);
                        if (cnt == 2) total += 6;
                        else if (cnt == 3) total += 35;
                    }
                }

                if (sim_board.in_bounds(r + 3 * dx, c + 3 * dy)) {
                    int cnt = 0;
                    bool blocked = false;
                    for (int k = 0; k < 4; ++k) {
                        char cell = mat[r + k * dx][c + k * dy];
                        if (cell == opp) { blocked = true; break; }
                        if (cell == sym) ++cnt;
                    }
                    if (!blocked) {
                        best4[d] = std::max(best4[d], cnt);
                        if (cnt == 2) total += 8;
                        else if (cnt == 3) total += 45;
                        else if (cnt == 4) total += 250;
                    }
                }
            }
        }
    }

    //Score best pair of different directions toward 3-in-a-row + 4-in-a-row
    int best_pair = 0;
    for (int d1 = 0; d1 < 4; ++d1) {
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 == d2) continue;
            int pair_score = best3[d1] * 12 + best4[d2] * 15;
            if (best3[d1] >= 3 && best4[d2] >= 3) pair_score += 300;
            else if (best3[d1] >= 2 && best4[d2] >= 3) pair_score += 120;
            else if (best3[d1] >= 3 && best4[d2] >= 2) pair_score += 90;
            best_pair = std::max(best_pair, pair_score);
        }
    }
    total += best_pair;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (mat[r][c] == sym) {
                total += (4 - std::abs(r - 2) - std::abs(c - 2));
            }
        }
    }

    return total;
}

//evaluate board for ai
int DiamondAIPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    char opp = opponent_symbol();
    int self_score = evaluate_symbol(sim_board, this->symbol, opp);
    int opp_score = evaluate_symbol(sim_board, opp, this->symbol);
    return self_score - static_cast<int>(opp_score * 1.1);
}

//sort moves by priority
std::vector<bgf::Move<char>> DiamondAIPlayer::order_moves(const bgf::Board<char>& sim_board, char sym) const {
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(sym);
    const auto& mat = sim_board.get_board_matrix();

    auto priority = [&](const bgf::Move<char>& m) {
        int r = m.get_x();
        int c = m.get_y();
        int score = 10 - (std::abs(r - 2) + std::abs(c - 2));
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (sim_board.in_bounds(nr, nc) && mat[nr][nc] != ' ') {
                    score += 5;
                }
            }
        }
        return score;
    };

    std::sort(moves.begin(), moves.end(), [&](const bgf::Move<char>& a, const bgf::Move<char>& b) {
        return priority(a) > priority(b);
    });

    return moves;
}

//alpha beta minimax search
int DiamondAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int max_depth,
                             bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> ai_player(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_player("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // check terminal and depth limit
    if (sim_board.is_win(ai_player)) return 100000 - depth;
    if (sim_board.is_win(opp_player)) return depth - 100000;
    if (sim_board.is_draw(ai_player)) return 0;
    if (depth >= max_depth) return evaluate(sim_board);

    if (is_maximizing) {
        int best = INT_MIN;
        for (const auto& move : order_moves(sim_board, this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, false, alpha, beta);
            sim_board.undo_move(move);

            best = std::max(best, score);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = INT_MAX;
        for (const auto& move : order_moves(sim_board, opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, max_depth, true, alpha, beta);
            sim_board.undo_move(move);

            best = std::min(best, score);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

//pick best ai move
std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = order_moves(*sim_board, this->symbol);
    if (candidates.empty()) return std::nullopt;

    // adjust depth by empty cells
    int empty_cells = static_cast<int>(candidates.size());
    int max_depth = 3;
    if (empty_cells <= 7) max_depth = 6;
    else if (empty_cells <= 12) max_depth = 4;

    int best_score = INT_MIN;
    std::optional<bgf::Move<char>> best_move = candidates.front();
    int alpha = INT_MIN;
    int beta = INT_MAX;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, max_depth, false, alpha, beta);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

//initialize console ui
DiamondUI::DiamondUI()
    : bgf::ConsoleUI<char>(3) {
}

//setup both players
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const std::array<char, 2> symbols = {'X', 'O'};
    const std::array<std::string, 2> labels = {"Player X", "Player O"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondAIPlayer>(name, symbols[i]);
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

//read player move input
std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// return game name
std::string DiamondGame::get_name() const {
    return "Diamond Tic-Tac-Toe (5x5)";
}

// return game description
std::string DiamondGame::get_description() const {
    return "Win by completing both a 3-in-a-row and a 4-in-a-row in different directions.";
}

// return game rules
std::string DiamondGame::get_rules() const {
    return
        "Played on a 5x5 grid. Players take turns placing X or O in an empty cell (row and col 0-4).\n"
        "You win by completing a line of 3 marks and a line of 4 marks in different directions\n"
        "(horizontal, vertical, or diagonal). The two lines may share one common mark.\n"
        "If all 25 cells are filled with no winner, the game is a draw.";
}

//run diamond game loop
void DiamondGame::play() {
    auto ui = std::make_shared<DiamondUI>();
    auto players = ui->setup_players();

    bool keep_playing = true;
    while (keep_playing && !std::cin.eof()) {
        auto board = std::make_shared<DiamondBoard>();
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
