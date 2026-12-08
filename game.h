#pragma once

#include <string>

namespace bgf {

    /**
     * @brief Plug-in interface for playable games registered in Menu.
     *
     * Keeps Menu decoupled from concrete game implementations.
     */
    class Game {
    public:
        virtual ~Game() = default;

        virtual std::string get_name() const = 0;
        virtual std::string get_description() const = 0;
        virtual std::string get_rules() const = 0;

        // Runs a complete game session.
        virtual void play() = 0;
    };

} // namespace bgf
