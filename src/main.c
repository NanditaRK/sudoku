#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "board.h"
#include "solver.h"

int main(int argc, char* argv[]){

    // arguments taken is difficult of game (0, 1, 2)
    printf("Welcome to the sudoku game!\n");

    srand(time(NULL));

    if(argc != 2){
        printf("Incorrect usage of arguments. Please specify the level(0, 1, 2)");
        return 1;
    }

    int level = atoi(argv[1]); // will default to 1 if invalid argument

    sudoku_game game = init_game(level);
    solve_sudoku(game.game_board);
    generate_puzzle_board(game.game_board, level);
    
    int fill_row;
    int fill_col;
    int fill_num;
    grid_position fill_position;

    while(!is_solved(game.game_board)){
        print_board(game.game_board);
        printf("Enter the row you want to fill (1-9): ");
        scanf("%d", &fill_row);
        printf("Enter the col you want to fill (1-9): ");
        scanf("%d", &fill_col);
        printf("Enter the number you want to fill the square with (1-9): ");
        scanf("%d", &fill_num);

        fill_position.row = fill_row - 1; // account for indexing
        fill_position.col = fill_col - 1; // account for indexing

        if(is_valid_move(game.game_board, fill_position, fill_num)){
            fill_square(game.game_board, fill_position, fill_num);
        } else {
            fprintf(stderr, "INCORRECT ANSWER!\n");
        }

    }

    return 0;
}