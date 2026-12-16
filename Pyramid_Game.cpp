
#include "Pyramid_Game.h"

// ================= Pyramid Board =================

// Constructor
PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK)
{
    rows = 3;
    columns = 5;

    board = vector<vector<char>>(
        rows, vector<char>(columns, INVALID)
    );

    for (int i = 0; i < rows; ++i)
    {
        int start = 2 - i;
        int end = 2 + i;

        for (int j = start; j <= end; ++j)
        {
            board[i][j] = BLANK;
        }
    }
}

// Update Board
bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol == BLANK || symbol == INVALID)
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// Check Win
bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != symbol)
                continue;

            // Horizontal
            if (j + 2 < columns &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;

            // Vertical
            if (i + 2 < rows &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;

            // Diagonal: Top-left to Bottom-right
            if (i + 2 < rows && j + 2 < columns &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            // Diagonal: Top-right to Bottom-left
            if (i + 2 < rows && j - 2 >= 0 &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol)
                return true;
        }
    }

    return false;
}

// Check Draw
bool PyramidBoard::is_draw(const bgf::Player<char>&) const
{
    return n_moves == 9;
}

// Get Valid Moves
vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}


// ================= Pyramid UI =================

// Constructor
PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

// Get Supported Player Type
bgf::PlayerType
PyramidUI::get_supported_player_type(const string& label)
{
    while (true)
    {
        bgf::PlayerType type = prompt_player_type(label);

        if (type != bgf::PlayerType::AI)
            return type;

        display_message(
            "Smart AI is not implemented for Pyramid Tic-Tac-Toe. "
            "Choose Human or Random Computer."
        );
    }
}

// Create Player
shared_ptr<bgf::Player<char>>
PyramidUI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type)
{
    if (type == bgf::PlayerType::RANDOM)
    {
        return make_shared<bgf::RandomPlayer<char>>(
            name, symbol
        );
    }

    return make_shared<bgf::Player<char>>(
        name, symbol, bgf::PlayerType::HUMAN
    );
}

// Setup Players
array<shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players()
{
    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 =
        get_supported_player_type("Player 1");

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 =
        get_supported_player_type("Player 2");

    return
    {
        create_player(name1, 'X', type1),
        create_player(name2, 'O', type2)
    };
}

// Get Human Move
optional<bgf::Move<char>>
PyramidUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;

    cout << player.get_name()
         << " (" << player.get_symbol()
         << "), enter row and column (0-based): ";

    if (!(cin >> x >> y))
    {
        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        return nullopt;
    }

    return bgf::Move<char>(
        x, y, player.get_symbol()
    );
}


// ================= Main =================

int main()
{
    auto board = make_shared<PyramidBoard>();

    auto ui = make_shared<PyramidUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(
        board,
        players,
        ui
    );

    game.run();

    return 0;
}
