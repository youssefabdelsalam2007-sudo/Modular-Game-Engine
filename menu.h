#pragma once

#include "Game.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace bgf {

    /**
     * @brief Console front-end: lists the registered games and starts the chosen one.
     *
     * Menu owns the games (composition) and talks to them only through Game,
     * so a new game is one add_game() call in main().
     */
    class Menu {
    public:
        explicit Menu(std::string title = "FCAI Board Games");

        // Registers a game; returns *this so calls can be chained.
        Menu& add_game(std::unique_ptr<Game> game);

        int get_game_count() const;

        // Main loop: runs until the user chooses Exit or the input ends.
        void run();

    private:
        std::string title;
        std::vector<std::unique_ptr<Game>> games;

        void print_banner() const;
        void print_games() const;
        void print_help() const;
        void show_rules() const;
        bool play_game(std::size_t index);
        void wait_for_enter() const;

        // Input helpers
        static bool read_line(std::string& line);    // exactly one line ("press Enter")
        static bool read_answer(std::string& line);  // skips blank lines (menu answers)
        static std::string trim(const std::string& text);
        static int parse_number(const std::string& text); // -1 when not a number
    };

} // namespace bgf
