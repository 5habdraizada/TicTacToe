#ifndef WIDGETS_H
#define WIDGETS_H

#include <stdbool.h>
#include "raylib.h"

#define WIN_W 450
#define WIN_H 450

bool ui_button(Rectangle r, const char *text);
void ui_draw_board(void);

#endif