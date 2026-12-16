#include "InfinityTicTacToe.h"

InfinityBoard::InfinityBoard() : Board<char>(3, 3, BLANK) {}

bool InfinityBoard::is_valid_symbol(char s) {
    return s == 'X' || s == 'O';
}

std::deque<InfinityBoard::Pos>& InfinityBoard::cells_of(char s) {
    return s == 'X' ? x_cells : o_cells;
}

const std::deque<InfinityBoard::Pos>& InfinityBoard::cells_of(char s) const {
    return s == 'X' ? x_cells : o_cells;
}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();

    if (!is_valid_symbol(s)) return false;
    if (!in_bounds(x, y)) return false;

    auto& q = cells_of(s);
    bool full = (q.size() == 3);
    bool on_own_oldest = full && q.front() == Pos{ x, y };

    if (board[x][y] != BLANK && !on_own_oldest) return false;

    std::optional<Pos> removed;
    if (full) {
        removed = q.front();
        q.pop_front();
        board[removed->first][removed->second] = BLANK;
    }

    board[x][y] = s;
    q.push_back({ x, y });
    ++n_moves;
    history.push_back({ s, x, y, removed });
    return true;
}

bool InfinityBoard::undo_move(const Move<char>& move) {
    if (history.empty()) return false;

    const Record& last = history.back();
    if (last.symbol != move.get_symbol() ||
        last.x != move.get_x() ||
        last.y != move.get_y())
        return false;

    Record r = last;
    history.pop_back();

    auto& q = cells_of(r.symbol);
    q.pop_back();
    board[r.x][r.y] = BLANK;

    if (r.removed) {
        board[r.removed->first][r.removed->second] = r.symbol;
        q.push_front(*r.removed);
    }
    --n_moves;
    return true;
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool InfinityBoard::is_lose(const Player<char>&) const { return false; }

bool InfinityBoard::is_draw(const Player<char>&) const { return false; }

std::unique_ptr<Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    if (!is_valid_symbol(symbol)) return moves;

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);

    const auto& q = cells_of(symbol);
    if (q.size() == 3)
        moves.emplace_back(q.front().first, q.front().second, symbol);

    return moves;
}

std::vector<InfinityBoard::Pos> InfinityBoard::cells_in_order(char symbol) const {
    if (!is_valid_symbol(symbol)) return {};
    const auto& q = cells_of(symbol);
    return std::vector<Pos>(q.begin(), q.end());
}

std::optional<InfinityBoard::Pos> InfinityBoard::oldest_cell(char symbol) const {
    if (!is_valid_symbol(symbol)) return std::nullopt;
    const auto& q = cells_of(symbol);
    if (q.empty()) return std::nullopt;
    return q.front();
}

InfinityAIPlayer::InfinityAIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int InfinityAIPlayer::evaluate(const InfinityBoard& b, char me) {
    char other = (me == 'X') ? 'O' : 'X';

    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };

    auto count_threats = [&](char s) {
        auto cells = b.cells_in_order(s);
        std::vector<InfinityBoard::Pos> live;
        if (cells.size() == 3) live.assign(cells.begin() + 1, cells.end());
        else live = cells;

        int threats = 0;
        for (const auto& line : lines) {
            int mine = 0, empty = 0;
            for (const auto& c : line) {
                InfinityBoard::Pos p{ c[0], c[1] };
                if (std::find(live.begin(), live.end(), p) != live.end()) ++mine;
                else if (b.get_cell(c[0], c[1]) == ' ') ++empty;
            }
            if (mine == 2 && empty == 1) ++threats;
        }
        return threats;
    };

    int score = 10 * (count_threats(me) - count_threats(other));

    char center = b.get_cell(1, 1);
    if (center == me) score += 3;
    else if (center == other) score -= 3;

    return score;
}

int InfinityAIPlayer::minimax(InfinityBoard& b, char me, char turn, int depth) {
    char other = (turn == 'X') ? 'O' : 'X';
    if (depth == 0) return evaluate(b, me);

    int best = (turn == me) ? -100000 : 100000;
    bool any = false;

    for (const auto& m : b.get_valid_moves(turn)) {
        if (!b.update_board(m)) continue;
        any = true;
        int score;
        if (b.has_line(turn))
            score = (turn == me) ? (1000 + depth) : -(1000 + depth);
        else
            score = minimax(b, me, other, depth - 1);
        b.undo_move(m);

        if (turn == me) best = std::max(best, score);
        else            best = std::min(best, score);
    }
    return any ? best : evaluate(b, me);
}

std::optional<Move<char>> InfinityAIPlayer::choose_move() {
    const Board<char>* real = get_board_ptr();
    if (!real) return std::nullopt;

    auto copy = real->clone();
    auto* b = dynamic_cast<InfinityBoard*>(copy.get());
    if (!b) return std::nullopt;

    char me = symbol;
    char other = (me == 'X') ? 'O' : 'X';

    std::optional<Move<char>> best_move;
    int best_score = std::numeric_limits<int>::min();

    for (const auto& m : b->get_valid_moves(me)) {
        if (!b->update_board(m)) continue;
        int score = b->has_line(me) ? 100000 : minimax(*b, me, other, MAX_DEPTH - 1);
        b->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

InfinityUI::InfinityUI() : ConsoleUI<char>(3) {}

std::array<std::shared_ptr<Player<char>>, 2> InfinityUI::setup_players() {
    const char symbols[2] = { 'X', 'O' };
    std::array<std::shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM)
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        else if (type == PlayerType::AI)
            players[i] = std::make_shared<InfinityAIPlayer>(name, symbols[i]);
        else
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}

std::optional<Move<char>> InfinityUI::get_human_move(const Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";
    int x, y;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return Move<char>(x, y, player.get_symbol());
}
int main() {
    auto ui = std::make_shared<InfinityUI>();
    auto board = std::make_shared<InfinityBoard>();

    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
