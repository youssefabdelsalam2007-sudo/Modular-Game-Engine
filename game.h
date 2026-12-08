#pragma once

#include <string>

namespace bgf {

    /**
     * @brief The plug-in point of the engine: one interface for every playable game.
     *
     * Menu only knows this interface, so adding a game never touches the menu code:
     * write a class that inherits from Game, implement play(), and register an
     * instance in main().
     */
    class Game {
    public:
        virtual ~Game() = default;

        virtual std::string get_name() const = 0;
        virtual std::string get_description() const = 0;
        virtual std::string get_rules() const = 0;

        // Runs one complete session: player setup, play, and the result.
        virtual void play() = 0;
    };

} // namespace bgf
