#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "matrix.h"
#include "ai.h"


GameMode game_mode = MODE_PVP;
int game_n = 3;
int game_turn = 1;
int game_result = 0;
Difficulty game_difficulty = DIFF_EASY;

void game_set_cell(int row, int col, int value) {
    if (game_n == 3) {
        mat3[row][col] = value;
    } else {
        mat4[row][col] = value;
    }
}

int game_cell(int row, int col) {
    if (game_n == 3) {
        return mat3[row][col];
    } else {
        return mat4[row][col];
    }
}

int game_check(void) {
    if (game_n == 3) {
        return check_winner(N3, N3, mat3);
    } else {
        return check_winner(N4, N4, mat4);
    }
}

void game_init(void) {
    srand((unsigned)time(NULL));
}

void game_start(void) {
    if (game_n != 3 && game_n != 4) {
        game_n = 3;
    }

    if (game_n == 3) {
        clear_matrix(N3, N3, mat3);
    } else {
        clear_matrix(N4, N4, mat4);
    }
    game_turn = 1;
    game_result = 0;
}

bool game_play(int row, int col) {
    if (game_result != 0) {
        return false;
    }
    if (row < 0 || row >= game_n || col < 0 || col >= game_n) {
        return false;
    }
    if (game_cell(row, col) != 0) {
        return false;
    }

    game_set_cell(row, col, game_turn);

    game_result = game_check();

    if (game_result == 0) {
        game_turn = (game_turn == 1) ? 2 : 1;
    }
    return true;
}

bool game_cpu_turn(void) {
    return game_mode == MODE_PVC && game_turn == 2 && game_result == 0;
}

void game_cpu_move(void) {
    Move m = ai_best_move();
    if (m.row >= 0) {
        game_play(m.row, m.col);
    }
}
