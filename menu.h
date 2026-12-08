#pragma once

#include "game.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace bgf {

    /**
     * @brief Console menu front-end that manages and launches registered Game instances.
     */
    class Menu {
    public:
        explicit Menu(std::string title = "FCAI Board Games");

        Menu& add_game(std::unique_ptr<Game> game);
        int get_game_count() const;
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

        static bool read_line(std::string& line);
        static bool read_answer(std::string& line);
        static std::string trim(const std::string& text);
        static int parse_number(const std::string& text);
    };

} // namespace bgf
