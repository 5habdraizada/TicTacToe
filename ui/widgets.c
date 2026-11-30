#include "widgets.h"
#include "game.h"

bool ui_button(Rectangle r, const char *text) {
    Vector2 m = GetMousePosition();
    bool hover = CheckCollisionPointRec(m, r);

    DrawRectangleRec(r, hover ? LIGHTGRAY : GRAY);
    DrawRectangleLinesEx(r, 2, DARKGRAY);

    int fs = 30;
    int tw = MeasureText(text, fs);
    DrawText(text, r.x + (r.width - tw) / 2, r.y + (r.height - fs) / 2, fs, BLACK);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void ui_draw_board(void) {
    int cell = WIN_W / game_n;
    int fs = cell * 0.55;

    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            DrawRectangleLines(c * cell, r * cell, cell, cell, DARKGRAY);
            int v = game_cell(r, c);
            if (v == 0) {
                continue;
            }
            const char *mark = (v == 1) ? "X" : "O";
            int x = c * cell + (cell - MeasureText(mark, fs)) / 2;
            int y = r * cell + (cell - fs) / 2;
            DrawText(mark, x, y, fs, (v == 1) ? RED : BLUE);
        }
    }
}