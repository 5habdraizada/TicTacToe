#include <stdio.h>
#include "matrix.h"

int matrix_3x3(int m[N3][N3]) {
    return 0;
}

int matrix_4x4(int m[N4][N4]) {
    return 0;
}

//Function to clear matrix
void clear_matrix(int rows, int cols, int m[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m[i][j] = 0;
        }
    }
}

//Function to print matrix
void print_matrix(int rows, int cols, int m[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

//Function to check winner
//Different checks like diagonal, column, row applied.
int check_winner(int rows, int cols, int m[rows][cols]) {
    //row: check if all elements i match element 0 in a row
    for (int i = 0; i < rows; i++) {
        if (m[i][0] != 0) {
            int j = 1;
            while (j < cols && m[i][j] == m[i][0]) j++;
            if (j == cols){
                return m[i][0];
            }
        }
    }
    // column: check if all elements j match element 0 in a column
    for (int j = 0; j<cols; j++) {
        if (m[0][j] != 0) {
            int i = 1;
            while (i < rows && m[i][j] == m[0][j]) i++;
            if (i == rows){
                return m[0][j];
            }
        }
    }

    //check for square board
    if (rows == cols) {
        //top left to bottom right diagonal
        if (m[0][0] != 0) {
            int k = 1;
            while (k < rows && m[k][k] == m[0][0]) k++;
            if (k == rows){
                return m[0][0];
            }
            //top right to bottom left diagonal
            if (m[0][cols - 1] != 0) {
                int k = 1;
                while (k < rows && m[k][cols - 1 - k] == m[0][cols - 1]) k++;
                if (k == rows){
                    return m[0][cols - 1];
                }
            }
        }
        //check for draw
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (m[i][j] == 0) {
                    return 0;
                }
        return 3;
    }
}