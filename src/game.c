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

bool is_solved(int** board){
    for(int i = 0; i < BOARD_SIZE; i++){
        for(int j = 0; j < BOARD_SIZE; j++){
            grid_position position = {i, j};
            if((board[i][j] == 0) || (!is_valid_move(board, position, board[i][j]))){
                return false;
            }
        }
    }

    return true;
}