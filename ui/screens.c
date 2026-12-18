#include "screens.h"
#include "widgets.h"
#include "game.h"

Screen screen_menu(void) {
    const char *title = "TIC TAC TOE";
    DrawText(title, (WIN_W - MeasureText(title, 40)) / 2, 80, 40, DARKGRAY);

    if (ui_button((Rectangle){WIN_W / 2 - 100, 180, 200, 60}, "Play")) {
        return SCREEN_MODE;
    }
    if (ui_button((Rectangle){WIN_W / 2 - 100, 270, 200, 60}, "Quit")) {
        return SCREEN_QUIT;
    }
    return SCREEN_MENU;
}

Screen screen_mode(void) {
    DrawText("Choose mode", 20, 20, 30, DARKGRAY);

    if (ui_button((Rectangle){20, 80, 200, 50}, game_mode == MODE_PVP ? "> 2 Player" : "2 Player")) {
        game_mode = MODE_PVP;
    }
    if (ui_button((Rectangle){230, 80, 200, 50}, game_mode == MODE_PVC ? "> vs CPU" : "vs CPU")) {
        game_mode = MODE_PVC;
    }
    if (ui_button((Rectangle){20, 160, 200, 50}, game_n == 3 ? "> 3x3" : "3x3")) {
        game_n = 3;
    }
    if (ui_button((Rectangle){230, 160, 200, 50}, game_n == 4 ? "> 4x4" : "4x4")) {
        game_n = 4;
    }

    if (game_mode == MODE_PVC) {
        if (ui_button((Rectangle){20, 240, 130, 50}, game_difficulty == DIFF_EASY ? "> Easy" : "Easy")) {
            game_difficulty = DIFF_EASY;
        }
        if (ui_button((Rectangle){160, 240, 130, 50}, game_difficulty == DIFF_MEDIUM ? "> Med" : "Med")) {
            game_difficulty = DIFF_MEDIUM;
        }
        if (ui_button((Rectangle){300, 240, 130, 50}, game_difficulty == DIFF_HARD ? "> Hard" : "Hard")) {
            game_difficulty = DIFF_HARD;
        }
    }

    if (ui_button((Rectangle){125, 330, 200, 60}, "Start")) {
        game_start();
        return SCREEN_GAME;
    }
    return SCREEN_MODE;
}

Screen screen_game(void) {
    int cell = WIN_W / game_n;

    if (game_cpu_turn()) {
        game_cpu_move();
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 p = GetMousePosition();
        game_play((int)(p.y / cell), (int)(p.x / cell));
    }

    ui_draw_board();

    if (game_result != 0) {
        return SCREEN_GAMEOVER;
    }
    if (IsKeyPressed(KEY_M)) {
        return SCREEN_MENU;
    }
    return SCREEN_GAME;
}

Screen screen_gameover(void) {
    ui_draw_board();
    DrawRectangle(0, 0, WIN_W, WIN_H, Fade(RAYWHITE, 0.8f));

    const char *msg = (game_result == 1) ? "X wins!" : (game_result == 2) ? "O wins!"
                                                                          : "Draw!";
    DrawText(msg, (WIN_W - MeasureText(msg, 50)) / 2, 120, 50, DARKGRAY);

    if (ui_button((Rectangle){125, 220, 200, 60}, "Play again")) {
        game_start();
        return SCREEN_GAME;
    }
    if (ui_button((Rectangle){125, 300, 200, 60}, "Menu")) {
        return SCREEN_MENU;
    }
    return SCREEN_GAMEOVER;
}