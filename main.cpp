
#include "Menu.h"
#include "XO_Game.h"
#include "MemoryTicTacToeGame.h"
#include "NumericalTicTacToeGame.h"

#include <memory>

int main() {

    bgf::Menu menu("FCAI Board Games");

    menu.add_game(std::make_unique<XOGame>());

    menu.add_game(
        std::make_unique<MemoryTicTacToeGame>()
    );

    menu.add_game(
        std::make_unique<NumericalTicTacToeGame>()
    );

    menu.run();

    return 0;
}
