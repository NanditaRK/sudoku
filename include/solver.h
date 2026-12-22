#ifndef SOLVER_H
#define SOLVER_H

#include <stdbool.h>

typedef struct {
    int row;
    int col;
} grid_position;

bool is_valid_move(int** board, grid_position position, int num);

grid_position find_empty(int** board);

int** solve_sudoku(int** board);

#endif