#include "menu.h"
#include "XO_Game.h"

#include <memory>

int main() {
    bgf::Menu menu("FCAI Board Games");
    menu.add_game(std::make_unique<XOGame>());
    menu.run();
    return 0;
}