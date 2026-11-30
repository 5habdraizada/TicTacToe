#include "raylib.h"
#include "game.h"
#include "widgets.h"
#include "screens.h"

int main(void) {
    InitWindow(WIN_W, WIN_H, "Tic Tac Toe");
    SetTargetFPS(60);

    game_init();
    Screen screen = SCREEN_MENU;

    while (!WindowShouldClose() && screen != SCREEN_QUIT) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (screen) {
            case SCREEN_MENU:     screen = screen_menu();     break;
            case SCREEN_MODE:     screen = screen_mode();     break;
            case SCREEN_GAME:     screen = screen_game();     break;
            case SCREEN_GAMEOVER: screen = screen_gameover(); break;
            case SCREEN_QUIT:                                 break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}