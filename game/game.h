#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

typedef enum { MODE_PVP, MODE_PVC } GameMode;

extern GameMode game_mode;
extern int game_n;
extern int game_turn;
extern int game_result;

void game_init(void);
void game_start(void);
bool game_play(int row, int col);
bool game_cpu_turn(void);
void game_cpu_move(void);
int game_cell(int row, int col);

#endif