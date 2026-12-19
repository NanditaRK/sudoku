#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "board.h"


sudoku_game init_game(LEVEL level){
    int** board = init_board();
    num_games++;

    sudoku_game game = {num_games, board, level, false};

    return game;
}