#pragma once

#include "BoardGame_Framework.h"
#include "Game.h"

#include <array>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

class WordTicTacToeBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary;
    bool dictionary_loaded = false;
    char last_player_symbol = ' ';

    bool load_dictionary(const std::string& dictionary_file);
    bool is_dictionary_word(const std::string& word) const;

public:
    explicit WordTicTacToeBoard(const std::string& dictionary_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool is_dictionary_loaded() const;
    std::string get_found_word() const;
};

class WordTicTacToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordTicTacToeConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};

class WordTicTacToeGame : public bgf::Game {
public:
    std::string get_name() const override;
    std::string get_description() const override;
    std::string get_rules() const override;
    void play() override;
};
