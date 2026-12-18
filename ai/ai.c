#include <stdlib.h>
#include "ai.h"
#include "game.h"

// Player and match outcome identifiers used by AI evaluation
#define HUMAN 1
#define CPU 2
#define DRAW 3

// Picks a random empty cell on the board (up to 4x4 = 16 cells).
static Move easy_move(void) {
    Move empty[16];
    int count = 0;

    // Collect all unoccupied coordinates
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

// Finds the first empty cell that immediately wins the game for `player`.
static Move winning_move(int player) {
    for (int r = 0; r < game_n; r++) {
        for (int c = 0; c < game_n; c++) {
            if (game_cell(r, c) == 0) {
                // Temporarily place `player`'s mark to test for a win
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

// Heuristic AI: take a win, block an immediate human win, else play randomly.
static Move medium_move(void) {
    // 1. Take winning move if available
    Move m = winning_move(CPU);
    if (m.row >= 0) {
        return m;
    }

    // 2. Block opponent's immediate winning move
    m = winning_move(HUMAN);
    if (m.row >= 0) {
        return m;
    }

    // 3. Fall back to a random open cell
    return easy_move();
}

// Depth-limited minimax search evaluating board states from CPU's perspective.
static int minimax(int player, int depth, int max_depth) {
    int result = game_check();
    // Prefer faster wins and slower losses via depth adjustments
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

    // Initialize best score for maximizing (CPU) or minimizing (HUMAN) player
    int best;
    if (player == CPU) {
        best = -1000;
    } else {
        best = 1000;
    }

    // Explore all legal child states and backtrack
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

// Evaluates candidate CPU moves with minimax and returns the highest-scoring one.
static Move hard_move(void) {
    // Search full depth on 3x3; cap depth on 4x4 to keep frame times responsive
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

// Dispatches move selection according to the active difficulty setting.
Move ai_best_move(void) {
    if (game_difficulty == DIFF_EASY) {
        return easy_move();
    }
    if (game_difficulty == DIFF_MEDIUM) {
        return medium_move();
    }
    return hard_move();
}