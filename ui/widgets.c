#include "widgets.h"
#include "game.h"

// Draws a clickable button and returns true on the frame it is clicked.
bool ui_button(Rectangle r, const char *text) {
    Vector2 m = GetMousePosition();
    bool hover = CheckCollisionPointRec(m, r);

    // Fill and outline the button; lighten on hover for feedback
    DrawRectangleRec(r, hover ? LIGHTGRAY : GRAY);
    DrawRectangleLinesEx(r, 2, DARKGRAY);

    // Center the label text inside the button rectangle
    int fs = 30;
    int tw = MeasureText(text, fs);
    DrawText(text, r.x + (r.width - tw) / 2, r.y + (r.height - fs) / 2, fs, BLACK);

    // Only register a click if the cursor is inside the button on press
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Draws the game_n x game_n grid and renders any placed X/O marks.
void ui_draw_board(void) {
    // Compute cell size and scale mark font relative to the cell
    int cell = WIN_W / game_n;
    int fs = cell * 0.55;

    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            // Draw the cell border
            DrawRectangleLines(c * cell, r * cell, cell, cell, DARKGRAY);

            // Read cell state: 0 = empty, 1 = X, 2 = O
            int v = game_cell(r, c);
            if (v == 0) {
                continue;
            }

            // Center and color-code the mark inside the cell
            const char *mark = (v == 1) ? "X" : "O";
            int x = c * cell + (cell - MeasureText(mark, fs)) / 2;
            int y = r * cell + (cell - fs) / 2;
            DrawText(mark, x, y, fs, (v == 1) ? RED : BLUE);
        }
    }
}