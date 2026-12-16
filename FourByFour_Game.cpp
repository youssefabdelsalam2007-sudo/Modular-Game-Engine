#include "FourByFour_Game.h"


FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK)
{
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin()) return false;

    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != symbol) return false;
    if (board[tx][ty] != BLANK) return false;
    if (abs(fx - tx) + abs(fy - ty) != 1) return false;

    board[fx][fy] = BLANK;
    board[tx][ty] = symbol;
    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != s) continue;

            // أفقي
            if (j + 2 < columns && board[i][j+1] == s && board[i][j+2] == s) return true;
            // رأسي
            if (i + 2 < rows && board[i+1][j] == s && board[i+2][j] == s) return true;
            // قطري ↘
            if (i + 2 < rows && j + 2 < columns &&
                board[i+1][j+1] == s && board[i+2][j+2] == s) return true;
            // قطري ↙
            if (i + 2 < rows && j - 2 >= 0 &&
                board[i+1][j-1] == s && board[i+2][j-2] == s) return true;
        }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const
{
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';

    if (get_valid_moves(opponent).empty())
        return true;

    return n_moves >= MAX_MOVES;
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    const int dx[4] = { -1, 1, 0, 0 };
    const int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != symbol) continue;

            for (int d = 0; d < 4; ++d)
            {
                int ni = i + dx[d];
                int nj = j + dy[d];
                if (in_bounds(ni, nj) && board[ni][nj] == BLANK)
                    moves.emplace_back(ni, nj, symbol, i, j);
            }
        }
    return moves;
}


FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType FourByFourUI::get_supported_player_type(const string& label)
{
    while (true)
    {
        bgf::PlayerType type = prompt_player_type(label);
        if (type != bgf::PlayerType::AI) return type;
        display_message("Smart AI is not implemented for 4x4 Tic-Tac-Toe. "
                        "Choose Human or Random Computer.");
    }
}

shared_ptr<bgf::Player<char>> FourByFourUI::create_player(
    const string& name, char symbol, bgf::PlayerType type)
{
    if (type == bgf::PlayerType::RANDOM)
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);
    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players()
{
    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = get_supported_player_type("Player 1");
    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = get_supported_player_type("Player 2");

    return { create_player(name1, 'X', type1), create_player(name2, 'O', type2) };
}

optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player)
{
    int fx, fy, tx, ty;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter from_row from_col to_row to_col (0-based): ";

    if (!(cin >> fx >> fy >> tx >> ty))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}

// ================= Main =================

int main()
{
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}