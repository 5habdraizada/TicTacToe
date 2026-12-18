#include "screens.h"
#include "widgets.h"
#include "game.h"

// Draws the main menu screen and returns the next screen state.
Screen screen_menu(void) {
    const char *title = "TIC TAC TOE";
    // Center the title text horizontally near the top of the window
    DrawText(title, (WIN_W - MeasureText(title, 40)) / 2, 80, 40, DARKGRAY);

    // Navigation buttons
    if (ui_button((Rectangle){WIN_W / 2 - 100, 180, 200, 60}, "Play")) {
        return SCREEN_MODE;
    }
    if (ui_button((Rectangle){WIN_W / 2 - 100, 270, 200, 60}, "Quit")) {
        return SCREEN_QUIT;
    }
    return SCREEN_MENU;
}

// Draws the game configuration screen (mode, board size, and CPU difficulty).
Screen screen_mode(void) {
    DrawText("Choose mode", 20, 20, 30, DARKGRAY);

    // Select game mode (2 Player vs CPU)
    // Prefix the active option with ">" for visual feedback
    if (ui_button((Rectangle){20, 80, 200, 50}, game_mode == MODE_PVP ? "> 2 Player" : "2 Player")) {
        game_mode = MODE_PVP;
    }
    if (ui_button((Rectangle){230, 80, 200, 50}, game_mode == MODE_PVC ? "> vs CPU" : "vs CPU")) {
        game_mode = MODE_PVC;
    }

    // Select board dimensions (3x3 or 4x4)
    if (ui_button((Rectangle){20, 160, 200, 50}, game_n == 3 ? "> 3x3" : "3x3")) {
        game_n = 3;
    }
    if (ui_button((Rectangle){230, 160, 200, 50}, game_n == 4 ? "> 4x4" : "4x4")) {
        game_n = 4;
    }

    // Show difficulty options only when playing against the CPU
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

    // Initialize game state and transition to gameplay
    if (ui_button((Rectangle){125, 330, 200, 60}, "Start")) {
        game_start();
        return SCREEN_GAME;
    }
    return SCREEN_MODE;
}

// Handles active gameplay input, CPU turns, and board rendering.
Screen screen_game(void) {
    // Calculate pixel width/height of a single grid cell
    int cell = WIN_W / game_n;

    if (game_cpu_turn()) {
        game_cpu_move();
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        // Convert mouse pixel coordinates to (row, col) grid indices
        Vector2 p = GetMousePosition();
        game_play((int)(p.y / cell), (int)(p.x / cell));
    }

    ui_draw_board();

    // Transition to game over once a winner or draw is detected
    if (game_result != 0) {
        return SCREEN_GAMEOVER;
    }
    // Shortcut to return to the main menu
    if (IsKeyPressed(KEY_M)) {
        return SCREEN_MENU;
    }
    return SCREEN_GAME;
}

// Draws the final board behind a translucent overlay with the match result.
Screen screen_gameover(void) {
    ui_draw_board();
    // Dim the board in the background so the result text stands out
    DrawRectangle(0, 0, WIN_W, WIN_H, Fade(RAYWHITE, 0.8f));

    // Determine result message (1 = X won, 2 = O won, otherwise draw)
    const char *msg = (game_result == 1) ? "X wins!" : (game_result == 2) ? "O wins!"
                                                                          : "Draw!";
    // Center the result message horizontally
    DrawText(msg, (WIN_W - MeasureText(msg, 50)) / 2, 120, 50, DARKGRAY);

    // Restart with the same settings
    if (ui_button((Rectangle){125, 220, 200, 60}, "Play again")) {
        game_start();
        return SCREEN_GAME;
    }
    // Return to the main menu
    if (ui_button((Rectangle){125, 300, 200, 60}, "Menu")) {
        return SCREEN_MENU;
    }
    return SCREEN_GAMEOVER;
}