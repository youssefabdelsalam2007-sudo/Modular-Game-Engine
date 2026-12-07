
#include <iostream>
#include "BoardGame_Framework.h"
using namespace std;

class NumBoard : public bgf::Board<int>
{
private:
    static constexpr int BLANK = 0;
    int last_x = -1;
    int last_y = -1;

public:
    NumBoard() : bgf::Board<int>(3, 3, BLANK)
    {
    }

    bool update_board(const bgf::Move<int> &move) override
    {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y))
            return false;

        if (board[x][y] != BLANK)
            return false;

        int number = move.get_symbol();

        if (number < 1 || number > 9)
            return false;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == number)
                    return false;
            }
        }

        board[x][y] = number;
        n_moves++;

        last_x = x;
        last_y = y;

        return true;
    }

    bool ChecSum(int x, int y) const
    {
        int SumRow = 0, SumCol = 0;
        int SumDiag1 = 0, SumDiag2 = 0;

        int CountRow = 0, CountCol = 0;
        int CountDiag1 = 0, CountDiag2 = 0;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (i == x && board[i][j] != BLANK)
                {
                    SumRow += board[i][j];
                    CountRow++;
                }

                if (j == y && board[i][j] != BLANK)
                {
                    SumCol += board[i][j];
                    CountCol++;
                }

                if (x == y && i == j && board[i][j] != BLANK)
                {
                    SumDiag1 += board[i][j];
                    CountDiag1++;
                }

                if (x + y == 2 && i + j == 2 && board[i][j] != BLANK)
                {
                    SumDiag2 += board[i][j];
                    CountDiag2++;
                }
            }
        }

        return (SumRow == 15 && CountRow == 3) ||
               (SumCol == 15 && CountCol == 3) ||
               (SumDiag1 == 15 && CountDiag1 == 3) ||
               (SumDiag2 == 15 && CountDiag2 == 3);
    }

    bool is_win(const bgf::Player<int> &player) const override
    {
        if (last_x == -1 || last_y == -1)
            return false;

        return ChecSum(last_x, last_y);
    }

    bool is_draw(const bgf::Player<int> &player) const override
    {
        return n_moves == 9;
    }
};

class NumericalUI : public bgf::ConsoleUI<int>
{
public:
    NumericalUI() : bgf::ConsoleUI<int>(3)
    {
    }

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override
    {
        string name1, name2;

        cout << "Enter Player 1 name: ";
        cin >> name1;

        cout << "Enter Player 2 name: ";
        cin >> name2;

        return {
            make_shared<bgf::Player<int>>(
                name1, 1, bgf::PlayerType::HUMAN),

            make_shared<bgf::Player<int>>(
                name2, 2, bgf::PlayerType::HUMAN)};
    }

    optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int> &player) override
    {
        int x, y, number;
        int symbol = player.get_symbol();

        if (symbol == 1)
            cout << "Available numbers: 1 3 5 7 9\n";
        else
            cout << "Available numbers: 2 4 6 8\n";

        cout << player.get_name() << ", enter row and column: ";
        cin >> x >> y;

        cout << "Enter your number: ";
        cin >> number;

        if (number % 2 != symbol % 2)
        {
            cout << "Wrong parity! Try again.\n";
            return nullopt;
        }

        return bgf::Move<int>(x, y, number);
    }
};


  int main()
{
    cout << "MAIN STARTED" << endl;


    
    auto board = make_shared<NumBoard>();
    auto ui = make_shared<NumericalUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();

    return 0;
}  