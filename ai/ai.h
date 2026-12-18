#ifndef AI_H
#define AI_H

typedef struct {
    int row;
    int col;
} Move;

Move ai_best_move(void);

#endif
