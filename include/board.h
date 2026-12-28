
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

#define BOARD_SIZE 9

typedef struct{
    int row;
    int col;
} grid_position;

/**
 * Initializes a 2D integer array with zero values.
 *
 * Returns the array.
 */
int** init_board(void);

/**
 * Chooses a random row, column position in the board.
 *
 * Returns a grid_position position.
 */
grid_position choose_random_position(void);

/**
 * Generates a board for user to solve with a specific difficulty level.
 *
 * Returns the generated sudoku puzzle board.
 */
int** generate_puzzle_board(int** board, int level);

/**
 * Takes in number from 1-9 that will be used to fill in a single square
 * on the board.
 *
 * Returns 1 on success, 0 on error.
 */
int fill_square(int** board, grid_position position, int fill_num);

/**
 * Prints all values of the sudoku board from left to right and top to bottom.
 */
void print_board(int** board);

/**
 * Frees all memory that is allocated for the board.
 */
void free_board(int** board);

#endif
