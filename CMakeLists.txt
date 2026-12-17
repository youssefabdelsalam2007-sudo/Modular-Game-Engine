set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Modular_Game_Engine
        BoardGame_Framework.h
        main.cpp
        XO_Game.cpp
        XO_Game.h
        game.h
        menu.h
        Menu.cpp
        Game1.cpp
        Game1.h
        SUS_Game.cpp
        SUS_Game.h
        FourInARow_Game.cpp
        FourInARow_Game.h
        NumericalTicTacToeGame.cpp
        NumericalTicTacToeGame.h
        MemoryTicTacToeGame.cpp
        MemoryTicTacToeGame.h
        memory_Tic-Tac-toe.h
        SmartAI_Player.h
        SmartAI_Player.cpp
        Diamond_Game.cpp
        Misere_Game.cpp
        FourByFour_Game.cpp
        FourByFour_Game.h
        Pyramid_Game.cpp
        Pyramid_Game.h
        InfinityTicTacToe.cpp
        InfinityTicTacToe.h
        FiveByFiveTicTacToe.cpp
        FiveByFiveTicTacToe.h
        WordTicTacToe.cpp
        WordTicTacToe.h
)