#ifndef SOLVER_H
#define SOLVER_H

#include <stdbool.h>

typedef struct {
    int row;
    int col;
} grid_position;

/**
 * Checks filling the digit num at the position is a valid move on the given board.
 * 
 * Returns true if valid move, false if otherwise. 
 */
bool is_valid_move(int** board, grid_position position, int num);

/**
 * Finds the row, column where the board has an empty square as denoted by the board being filled with a 0.
 * 
 * Returns a grid_position struct.
 */
grid_position find_empty(int** board);

/**
 * Given a number n, creates an array of size n with digits from 1-n shuffled.
 * 
 * Returns the shuffled array of digits.
 */
int* shuffle_digits(int n);

/**
 * Given a sudoku_board, solves the board and returns true if solved or false if not yet solved.
 * 
 * Returns true if solved, false otherwise.
 */
bool solve_sudoku(int** board);

#endif