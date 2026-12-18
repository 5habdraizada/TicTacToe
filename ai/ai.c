#include <stdlib.h>
#include "ai.h"
#include "game.h"

#define HUMAN 1
#define CPU 2
#define DRAW 3

static Move easy_move(void) {
    Move empty[16];
    int count = 0;

    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            if (game_cell(r, c) == 0) {
                empty[count].row = r;
                empty[count].col = c;
                count++;
            }
        }
    }

    if (count == 0) {
        Move none = {-1, -1};
        return none;
    }
    return empty[rand() % count];
}

static Move winning_move(int player) {
    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            if (game_cell(r, c) == 0) {
                game_set_cell(r, c, player);
                int result = game_check();
                game_set_cell(r, c, 0);

                if (result == player) {
                    Move m = {r, c};
                    return m;
                }
            }
        }
    }
    Move none = {-1, -1};
    return none;
}

static Move medium_move(void) {
    Move m = winning_move(CPU);
    if (m.row >= 0) {
        return m;
    }

    m = winning_move(HUMAN);
    if (m.row >= 0) {
        return m;
    }

    return easy_move();
}

static int minimax(int player, int depth, int max_depth) {
    int result = game_check();
    if (result == CPU) {
        return 10 - depth;
    }
    if (result == HUMAN) {
        return depth - 10;
    }
    if (result == DRAW) {
        return 0;
    }
    if (depth == max_depth) {
        return 0;
    }

    int best;
    if (player == CPU) {
        best = -1000;
    } else {
        best = 1000;
    }

    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            if (game_cell(r, c) == 0) {
                game_set_cell(r, c, player);
                int next = (player == CPU) ? HUMAN : CPU;
                int score = minimax(next, depth + 1, max_depth);
                game_set_cell(r, c, 0);

                if (player == CPU && score > best) {
                    best = score;
                }
                if (player == HUMAN && score < best) {
                    best = score;
                }
            }
        }
    }
    return best;
}

static Move hard_move(void) {
    int max_depth;
    if (game_n == 3) {
        max_depth = 9;
    } else {
        max_depth = 5;
    }

    Move best = {-1, -1};
    int best_score = -1000;

    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            if (game_cell(r, c) == 0) {
                game_set_cell(r, c, CPU);
                int score = minimax(HUMAN, 1, max_depth);
                game_set_cell(r, c, 0);
                if (score > best_score) {
                    best_score = score;
                    best.row = r;
                    best.col = c;
                }
            }
        }
    }
    return best;
}

Move ai_best_move(void) {
    if (game_difficulty == DIFF_EASY) {
        return easy_move();
    }
    if (game_difficulty == DIFF_MEDIUM) {
        return medium_move();
    }
    return hard_move();
}
