
#include "board.h"

#include <stdlib.h>
#include <stdio.h>

int** init_board(){

    // allocate memory for row pointers
    int** board = malloc(BOARD_SIZE * sizeof(int*));

    if(board == NULL){
        return NULL;
    }

    // allocate memory that can fit all column pointers for each row
    for(int row = 0; row < BOARD_SIZE; row++){

        board[row] = malloc(BOARD_SIZE * sizeof(int));

        // frees the row if for some reason pointer at board[row] isn't initialized correctly
        if(board[row] == NULL){
            for(int i = 0; i < row; i++){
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

    if(board == NULL){
        return NULL;
    }

    int clues;

    switch(level){
        case 0:
            clues = 50;
            break;
        case 1:
            clues = 45;
            break;
        case 2:
            clues = 41;
            break;
        default:
            return NULL;
    }

    int positions[BOARD_SIZE * BOARD_SIZE];

    // initialize array with all possible board positions
    for(int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++){
        positions[i] = i;
    }

    // shuffle board positions
    for(int i = BOARD_SIZE * BOARD_SIZE - 1; i > 0; i--){

        int j = rand() % (i + 1);

        int temp = positions[i];
        positions[i] = positions[j];
        positions[j] = temp;
    }

    int to_solve_cells = (BOARD_SIZE * BOARD_SIZE) - clues;

    // remove random cells from the board
    for(int i = 0; i < to_solve_cells; i++){

        int row = positions[i] / BOARD_SIZE;
        int col = positions[i] % BOARD_SIZE;

        board[row][col] = 0;
    }

    return board;
}


int fill_square(int** board, grid_position position, int fill_num){

    if(board == NULL || position.row < 0 || position.row >= BOARD_SIZE || position.col < 0 || position.col >= BOARD_SIZE || fill_num < 1 || fill_num > 9){
        return 0;
    }

    board[position.row][position.col] = fill_num;

    return 1;
}


void print_board(int** board){

    if(board == NULL){
        return;
    }

    for(int row = 0; row < BOARD_SIZE; row++){

        if(row % 3 == 0){
            printf("+-------+-------+-------+\n");
        }

        for(int col = 0; col < BOARD_SIZE; col++){
            if(col % 3 == 0){
                printf("| ");
            }
            if(board[row][col] == 0){
                printf(". ");
            } else{
                printf("%d ", board[row][col]);
            }
        }

        printf("|\n");
    }

    printf("+-------+-------+-------+\n");
}


void free_board(int** board){

    if(board == NULL){
        return;
    }

    for(int i = 0; i < BOARD_SIZE; i++){
        free(board[i]);
    }

    free(board);
}
