#ifndef MATRIX_H
#define MATRIX_H

#define N3 3
#define N4 4

extern int mat3[N3][N3];
extern int mat4[N4][N4];

void clear_matrix(int rows, int cols, int m[rows][cols]);
void print_matrix(int rows, int cols, int m[rows][cols]);
int check_winner(int rows, int cols, int m[rows][cols]);

#endif