
#include "solver.h"
#include "board.h"

#include <stdlib.h>
#include <stdio.h>

bool is_valid_move(int** board, grid_position position, int num){

    if(board == NULL ||
       position.row < 0 || position.row >= BOARD_SIZE ||
       position.col < 0 || position.col >= BOARD_SIZE ||
       num < 1 || num > 9){

        return false;
    }

    // check if num is already in the row
    for(int i = 0; i < BOARD_SIZE; i++){

        if((num == board[position.row][i]) && (i != position.col)){
            return false;
        }
    }

    // check if num is already in the col
    for(int i = 0; i < BOARD_SIZE; i++){

        if((num == board[i][position.col]) && (i != position.row)){
            return false;
        }
    }

    // check if num is already in the 3x3 grid
    int start_row = 3 * (position.row / 3);
    int end_row = start_row + 3;
    int start_col = 3 * (position.col / 3);
    int end_col = start_col + 3;

    for(int r = start_row; r < end_row; r++){

        for(int c = start_col; c < end_col; c++){

            if((board[r][c] == num) &&
               (r != position.row || c != position.col)){

                return false;
            }
        }
    }

    return true;
}


grid_position find_empty(int** board){

    for(int i = 0; i < BOARD_SIZE; i++){

        for(int j = 0; j < BOARD_SIZE; j++){

            if(board[i][j] == 0){

                grid_position position = {i, j};

                return position;
            }
        }
    }

    grid_position position = {-1, -1};

    return position;
}


int* shuffle_digits(int n){

    if(n <= 0){
        return NULL;
    }

    int* digits = malloc(n * sizeof(int));

    if(digits == NULL){
        return NULL;
    }

    for(int i = 0; i < n; i++){
        digits[i] = i + 1;
    }

    for(int i = n - 1; i > 0; i--){

        int j = rand() % (i + 1);

        // swap arr[i] with the element at random index
        int temp = digits[i];
        digits[i] = digits[j];
        digits[j] = temp;
    }

    return digits;
}


bool solve_sudoku(int** board){

    if(board == NULL){
        return false;
    }

    grid_position position = find_empty(board);

    if(position.row == -1 || position.col == -1){
        return true;
    }

    int* nums = shuffle_digits(BOARD_SIZE);

    if(nums == NULL){
        return false;
    }

    bool solved = false;

    for(int i = 0; i < BOARD_SIZE; i++){

        if(is_valid_move(board, position, nums[i])){

            board[position.row][position.col] = nums[i];

            if(solve_sudoku(board)){
                solved = true;
                break;
            }

            board[position.row][position.col] = 0; // backtrack
        }
    }

    free(nums);

    return solved;
}
