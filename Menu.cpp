#include "Menu.h"

#include <cctype>
#include <iostream>
#include <utility>

namespace bgf {

    // ==================== Menu ====================

    Menu::Menu(std::string title)
        : title(std::move(title)) {
    }

    Menu& Menu::add_game(std::unique_ptr<Game> game) {
        if (game) {
            games.push_back(std::move(game));
        }
        return *this;
    }

    int Menu::get_game_count() const {
        return static_cast<int>(games.size());
    }

    void Menu::run() {
        while (true) {
            print_banner();

            if (games.empty()) {
                std::cout << "No games are registered yet.\n";
                return;
            }

            print_games();
            std::cout << "\n   H) Help        R) Rules       0) Exit\n";
            std::cout << "\nChoose a game: ";

            std::string line;
            if (!read_answer(line)) {        // input closed (Ctrl+Z / Ctrl+D)
                std::cout << "\nGoodbye!\n";
                return;
            }

            const std::string choice = trim(line);
            if (choice.empty()) {
                continue;
            }

            const char first =
                static_cast<char>(std::tolower(static_cast<unsigned char>(choice[0])));

            if (choice == "0" || first == 'q') {
                break;                        // clean exit
            }
            if (first == 'h') {
                print_help();
                wait_for_enter();
                continue;
            }
            if (first == 'r') {
                show_rules();
                continue;
            }

            const int number = parse_number(choice);
            if (number < 1 || number > get_game_count()) {
                std::cout << "\n   '" << choice << "' is not a valid choice.\n";
                wait_for_enter();
                continue;
            }

            play_game(static_cast<std::size_t>(number - 1));
        }

        std::cout << "\nGoodbye! Thanks for playing.\n";
    }

    bool Menu::play_game(std::size_t index) {
        if (index >= games.size()) {
            return false;
        }

        Game& game = *games[index];
        std::cout << "\nStarting " << game.get_name() << "...\n";
        game.play();

        std::cout << "\n----------------------------------------\n";
        wait_for_enter();
        return true;
    }

    // ==================== Display ====================

    void Menu::print_banner() const {
        const std::string line(title.size() + 8, '=');

        std::cout << "\n" << line << "\n";
        std::cout << "    " << title << "\n";
        std::cout << line << "\n";
    }

    void Menu::print_games() const {
        for (std::size_t i = 0; i < games.size(); ++i) {
            std::cout << " " << (i + 1) << ") " << games[i]->get_name() << "\n";
            std::cout << "    " << games[i]->get_description() << "\n";
        }
    }

    void Menu::print_help() const {
        std::cout << "\n------------------------------ HELP ------------------------------\n"
            << " Type the number of a game to start it.\n"
            << " H  shows this help text.\n"
            << " R  lets you read the rules of any game before playing.\n"
            << " 0  exits the program.\n"
            << "\n Player types offered when a game starts:\n"
            << "   1. Human     - you enter the moves yourself.\n"
            << "   2. Random    - the computer picks a random legal move.\n"
            << "   3. Smart AI  - the computer plays with the best strategy.\n"
            << "\n A move is two numbers, row then column, both starting from 0.\n"
            << " The board prints its row and column numbers above it.\n"
            << "------------------------------------------------------------------\n";
    }

    void Menu::show_rules() const {
        if (games.empty()) {
            return;
        }

        std::cout << "\nWhich game's rules? (0 to cancel): ";

        std::string line;
        if (!read_answer(line)) {
            return;
        }

        const int number = parse_number(trim(line));
        if (number == 0) {
            return;
        }
        if (number < 1 || number > get_game_count()) {
            std::cout << "\n   There is no game with that number.\n";
            wait_for_enter();
            return;
        }

        const Game& game = *games[static_cast<std::size_t>(number - 1)];

        std::cout << "\n--------------- " << game.get_name() << " ---------------\n";
        std::cout << game.get_rules() << "\n";
        wait_for_enter();
    }

    // ==================== Input ====================

    bool Menu::read_line(std::string& line) {
        return static_cast<bool>(std::getline(std::cin, line));
    }

    bool Menu::read_answer(std::string& line) {
        return static_cast<bool>(std::getline(std::cin >> std::ws, line));
    }

    std::string Menu::trim(const std::string& text) {
        const std::string whitespace = " \t\r\n";
        const std::size_t first = text.find_first_not_of(whitespace);

        if (first == std::string::npos) {
            return "";
        }

        const std::size_t last = text.find_last_not_of(whitespace);
        return text.substr(first, last - first + 1);
    }

    int Menu::parse_number(const std::string& text) {
        if (text.empty()) {
            return -1;
        }

        for (const char ch : text) {
            if (!std::isdigit(static_cast<unsigned char>(ch))) {
                return -1;
            }
        }

        try {
            return std::stoi(text);
        }
        catch (...) {                    // number too large for int
            return -1;
        }
    }

    void Menu::wait_for_enter() const {
        std::cout << "\nPress Enter to return to the menu: ";

        std::string ignored;
        read_line(ignored);
    }

} // namespace bgf
