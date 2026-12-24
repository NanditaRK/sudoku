#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

static int num_games = 0;

typedef enum{
    EASY = 0,
    MEDIUM = 1,
    HARD = 2,
} LEVEL;

typedef struct{
    int id;
    int** game_board;
    LEVEL level;
    bool completed;

} sudoku_game;

/**
 * Creates a brand new sudoku_game with the user specified difficulty
 * level.
 * 
 * Returns a sudoku_game.
 */
sudoku_game init_game(LEVEL level);

/**
 * Increases the static global counter of games that have been created.
 */
void increase_num_games();

/**
 * Decreases the static global counter of games that have been created. 
 * Typically to be used if user wants to cancel the number of games.
 */
void decrease_num_games();

/**
 * Returns wether or not a board has been solved.
 */
bool is_solved(int** board);




#endif