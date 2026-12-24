
#include "board.h"
#include "game.h"

#include <stdlib.h>
#include <stdio.h>

int** init_board(){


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
            board[row][col] = 0;
        }
    }

    return board;
}

grid_position choose_random_position(){
    int row = rand() % BOARD_SIZE;
    int col = rand() % BOARD_SIZE;

    grid_position random_position = {row, col};

    return random_position;
}

int** generate_puzzle_board(int** board, int level){

    int clues;

    switch(level){
        case 0:
            clues = 50;
        case 1:
            clues = 45;
        case 2: 
            clues = 41;
        default:
            clues = 50;
    }

    int to_solve_cells = (BOARD_SIZE * BOARD_SIZE) - clues;


    for(int i = 0; i < to_solve_cells; i++){
        grid_position position;
        do{
            position = choose_random_position();
        } while(board[position.row][position.col] == 0);

        board[position.row][position.col] = 0;

    }

    return board;

}

int fill_square(int** board, grid_position position, int fill_num){

    board[position.row][position.col] = fill_num;

    return fill_num;
}

void print_board(int** board){

    if(board == NULL){
        return;
    }

    for(int row = 0; row < BOARD_SIZE; row++){
        for(int col = 0; col < BOARD_SIZE; col++){

            int val = board[row][col];

            if(col == BOARD_SIZE - 1){
                printf("%d\n", val);
            } else {
                printf("%d ", val);
            }
        }
    }
}
