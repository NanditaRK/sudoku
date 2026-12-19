
#include "board.h"
#include "game.h"

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int** init_board(){

    srand(time(NULL));

    // allocate memory for row pointers
    int** board = malloc(BOARD_SIZE * sizeof(int*));

    if (board == NULL) {
        return NULL;
    }

    // allocate memory that can fit all column pointers for each row
    for(int row = 0; row < BOARD_SIZE; row++){

        board[row] = malloc(BOARD_SIZE * sizeof(int));

        // frees the row if for some reason pointer at board[row] isnt't initialized correctly
        if (board[row] == NULL) {
            for (int i = 0; i < row; i++) {
                free(board[i]);
            }
            free(board);
            return NULL;
        }

        for(int col = 0; col < BOARD_SIZE; col++){
            board[row][col] = (rand() % 9) + 1;
        }
    }

    return board;
}

void print_board(sudoku_game game){

    if(game.game_board == NULL){
        return;
    }

    for(int row = 0; row < BOARD_SIZE; row++){
        for(int col = 0; col < BOARD_SIZE; col++){

            int val = game.game_board[row][col];

            if(col == BOARD_SIZE - 1){
                printf("%d\n", val);
            } else {
                printf("%d ", val);
            }
        }
    }
}
