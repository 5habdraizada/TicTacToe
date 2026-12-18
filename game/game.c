#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "matrix.h"
#include "ai.h"

// Global game configuration and match state
GameMode game_mode = MODE_PVP;            // Player-vs-player or player-vs-CPU
int game_n = 3;                           // Active board size (3x3 or 4x4)
int game_turn = 1;                        // Current player turn (1 = X, 2 = O)
int game_result = 0;                      // Match outcome (0 = ongoing, 1/2 = winner, 3 = draw)
Difficulty game_difficulty = DIFF_EASY;   // CPU AI difficulty level

// Writes a mark into the active board matrix (3x3 or 4x4).
void game_set_cell(int row, int col, int value) {
    if (game_n == 3) {
        mat3[row][col] = value;
    } else {
        mat4[row][col] = value;
    }
}

// Reads the value at (row, col) from the active board matrix.
int game_cell(int row, int col) {
    if (game_n == 3) {
        return mat3[row][col];
    } else {
        return mat4[row][col];
    }
}

// Evaluates the active board for a win, draw, or ongoing game.
int game_check(void) {
    if (game_n == 3) {
        return check_winner(N3, N3, mat3);
    } else {
        return check_winner(N4, N4, mat4);
    }
}

// Seeds the RNG once at startup for randomized moves (e.g., easy AI).
void game_init(void) {
    srand((unsigned)time(NULL));
}

// Resets the board and match state for a new round.
void game_start(void) {
    // Fallback to 3x3 if board size is invalid
    if (game_n != 3 && game_n != 4) {
        game_n = 3;
    }

    // Clear the active board matrix
    if (game_n == 3) {
        clear_matrix(N3, N3, mat3);
    } else {
        clear_matrix(N4, N4, mat4);
    }

    // Player 1 (X) always starts with no result yet
    game_turn = 1;
    game_result = 0;
}

// Attempts to place the current player's mark at (row, col) and advances state.
bool game_play(int row, int col) {
    // Reject moves after the match has ended
    if (game_result != 0) {
        return false;
    }
    // Reject out-of-bounds coordinates
    if (row < 0 || row >= game_n || col < 0 || col >= game_n) {
        return false;
    }
    // Reject moves on already occupied cells
    if (game_cell(row, col) != 0) {
        return false;
    }

    game_set_cell(row, col, game_turn);

    // Update match outcome and swap turns only if the game continues
    game_result = game_check();
    if (game_result == 0) {
        game_turn = (game_turn == 1) ? 2 : 1;
    }
    return true;
}

// Returns true when it is player 2's (CPU's) turn in an active vs-CPU match.
bool game_cpu_turn(void) {
    return game_mode == MODE_PVC && game_turn == 2 && game_result == 0;
}

// Requests the AI's chosen move and applies it to the board.
void game_cpu_move(void) {
    Move m = ai_best_move();
    if (m.row >= 0) {
        game_play(m.row, m.col);
    }
}