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
    print_board(game.game_board);

    return 0;
}