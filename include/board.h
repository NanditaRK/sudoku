#ifndef BOARD_H
#define BOARD_H

#define BOARD_SIZE 9

/**
 * Initializes a 2D integer array with random values.
 * 
 * Returns the array.
 */
int** init_board();

/**
 * Takes in number from 0-9 that will be used to fill in a single square
 * on the board.
 * 
 * Returns 1 on success, 0 on error.
 */
int fill_square(int row, int col, int fill_num);

/**
 * Prints all values of the sudoku board from left to right and top to bottom.
 * 
 */
void print_board();

/**
 * Frees all memory that is allocated for the board.
 * 
 */
void free_board();

#endif