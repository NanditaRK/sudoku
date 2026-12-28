
#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "board.h"

typedef enum{
    EASY = 0,
    MEDIUM = 1,
    HARD = 2
} LEVEL;

typedef struct{
    int id;
    int** game_board;
    LEVEL level;
    bool completed;
    bool fixed_cells[BOARD_SIZE][BOARD_SIZE];
} sudoku_game;

/**
 * Creates a brand new sudoku_game with the user specified difficulty
 * level.
 *
 * Returns a sudoku_game.
 */
sudoku_game init_game(LEVEL level);

/**
 * Gets a valid integer input from the user within a specified range.
 *
 * Returns the integer input or -1 on EOF.
 */
int get_valid_input(const char *prompt, int min, int max);

/**
 * Runs the sudoku game and allows the user to fill in empty squares.
 *
 * Returns true if the game is completed, false otherwise.
 */
bool play_game(sudoku_game *game);

/**
 * Returns whether or not a board has been solved.
 */
bool is_solved(int** board);

#endif
