#include "Menu.h"
#include "XO_Game.h"
#include "MemoryTicTacToeGame.h"
#include "NumericalTicTacToeGame.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFiveTicTacToe.h"
#include "WordTicTacToe.h"


#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

    class SUSGame : public bgf::Game {
    public:
        std::string get_name() const override {
            return "SUS Game";
        }

        std::string get_description() const override {
            return "Form S-U-S sequences on the board to score points.";
        }

        std::string get_rules() const override {
            return
                "Players take turns placing their symbol to form S-U-S sequences\n"
                "(horizontally, vertically, or diagonally).\n"
                "The player who forms the most S-U-S sequences wins.";
        }

        void play() override {
            auto ui = std::make_shared<bgf::SUSUI>();
            auto players = ui->setup_players();

            bool keep_playing = true;
            while (keep_playing && !std::cin.eof()) {
                auto board = std::make_shared<bgf::SUSBoard>();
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
    };

    class FourInARowGame : public bgf::Game {
    public:
        std::string get_name() const override {
            return "Four-in-a-Row";
        }

        std::string get_description() const override {
            return "Connect four of your symbols in a row, column, or diagonal.";
        }

        std::string get_rules() const override {
            return
                "Players take turns dropping their symbol into a column.\n"
                "The symbol falls to the lowest available row in that column.\n"
                "Win: four of your symbols connected horizontally, vertically, or diagonally.";
        }

        void play() override {
            auto ui = std::make_shared<bgf::FourInARowUI>();
            auto players = ui->setup_players();

            bool keep_playing = true;
            while (keep_playing && !std::cin.eof()) {
                auto board = std::make_shared<bgf::FourInARowBoard>();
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
    };

} // namespace

int main() {
    bgf::Menu menu("FCAI Board Games");

    menu.add_game(std::make_unique<XOGame>());
    menu.add_game(std::make_unique<MemoryTicTacToeGame>());
    menu.add_game(std::make_unique<NumericalTicTacToeGame>());
    menu.add_game(std::make_unique<SUSGame>());
    menu.add_game(std::make_unique<FourInARowGame>());
    menu.add_game(std::make_unique<FiveByFiveTicTacToeGame>());
    menu.add_game(std::make_unique<WordTicTacToeGame>());
    menu.run();

    return 0;
}