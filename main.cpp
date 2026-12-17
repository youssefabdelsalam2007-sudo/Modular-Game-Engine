#include "Menu.h"
#include "XO_Game.h"
#include "MemoryTicTacToeGame.h"
#include "NumericalTicTacToeGame.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "InfinityTicTacToe.h"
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

    class FourByFourGame : public bgf::Game {
    public:
        std::string get_name() const override {
            return "4x4 Tic-Tac-Toe";
        }

        std::string get_description() const override {
            return "Slide one of your 4 tokens orthogonally to align three in a row.";
        }

        std::string get_rules() const override {
            return
                "Played on a 4x4 grid where each player starts with 4 tokens.\n"
                "Move one of your tokens to an adjacent horizontal or vertical empty cell.\n"
                "Win: align three of your tokens in a row, column, or diagonal.";
        }

        void play() override {
            auto ui = std::make_shared<FourByFourUI>();
            auto players = ui->setup_players();

            bool keep_playing = true;
            while (keep_playing && !std::cin.eof()) {
                auto board = std::make_shared<FourByFourBoard>();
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

    class PyramidGame : public bgf::Game {
    public:
        std::string get_name() const override {
            return "Pyramid Tic-Tac-Toe";
        }

        std::string get_description() const override {
            return "Align three marks on a 1-3-5 pyramid-shaped board.";
        }

        std::string get_rules() const override {
            return
                "Played on a pyramid grid with 1 cell on top, 3 in the middle, and 5 at the base.\n"
                "Players take turns placing X or O in valid empty cells.\n"
                "Win: align three of your marks horizontally, vertically, or diagonally.";
        }

        void play() override {
            auto ui = std::make_shared<PyramidUI>();
            auto players = ui->setup_players();

            bool keep_playing = true;
            while (keep_playing && !std::cin.eof()) {
                auto board = std::make_shared<PyramidBoard>();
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

    class InfinityGame : public bgf::Game {
    public:
        std::string get_name() const override {
            return "Infinity Tic-Tac-Toe (3x3)";
        }

        std::string get_description() const override {
            return "3x3 Tic-Tac-Toe where each player's oldest mark vanishes after 3 marks.";
        }

        std::string get_rules() const override {
            return
                "Played on a 3x3 grid where each player can have at most 3 marks on the board.\n"
                "Once a player has 3 marks, placing a new mark removes their oldest mark.\n"
                "Win: align three marks in a row, column, or diagonal before they vanish.";
        }

        void play() override {
            auto ui = std::make_shared<InfinityUI>();
            auto players = ui->setup_players();

            bool keep_playing = true;
            while (keep_playing && !std::cin.eof()) {
                auto board = std::make_shared<InfinityBoard>();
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
    menu.add_game(std::make_unique<MisereGame>());
    menu.add_game(std::make_unique<DiamondGame>());
    menu.add_game(std::make_unique<FourByFourGame>());
    menu.add_game(std::make_unique<PyramidGame>());
    menu.add_game(std::make_unique<InfinityGame>());
    menu.add_game(std::make_unique<FiveByFiveTicTacToeGame>());
    menu.add_game(std::make_unique<WordTicTacToeGame>());

    menu.run();

    return 0;
}