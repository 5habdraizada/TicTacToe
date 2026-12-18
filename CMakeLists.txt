cmake_minimum_required(VERSION 3.20)
project(TicTacToe C)

set(CMAKE_C_STANDARD 17)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(TicTacToe
        main/main.c
        matrix/matrix.c
        game/game.c
        ui/widgets.c
        ui/screens.c
        ai/ai.c
        game/game.h
        ui/widgets.h
        ui/screens.h
        ai/ai.h
)

target_include_directories(TicTacToe PRIVATE matrix game ui ai)
target_link_libraries(TicTacToe raylib)