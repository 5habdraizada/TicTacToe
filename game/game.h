#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

typedef enum { MODE_PVP, MODE_PVC } GameMode;
typedef enum { DIFF_EASY, DIFF_MEDIUM, DIFF_HARD } Difficulty;

extern GameMode game_mode;
extern int game_n;
extern int game_turn;
extern int game_result;
extern Difficulty game_difficulty;

void game_init(void);
void game_start(void);
bool game_play(int row, int col);
bool game_cpu_turn(void);
void game_cpu_move(void);
int game_cell(int row, int col);
void game_set_cell(int row, int col, int value);
int game_check(void);

#endif