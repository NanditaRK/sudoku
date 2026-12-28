
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#include "game.h"
#include "board.h"
#include "solver.h"
#include "timer.h"
#include "stats.h"


int main(void){

    srand(time(NULL));

    game_statistics stats;

    // initialize statistics
    init_statistics(&stats);

    // load previously saved statistics
    if(!load_statistics(&stats, "stats.dat")){
        printf("No previous statistics found. Starting fresh.\n");
    }

    printf("Welcome to the sudoku game!\n\n");

    print_statistics(&stats);

    printf("\nInput N to start a new game or any other key to exit: ");

    char user_input[100];

    if(fgets(user_input, sizeof(user_input), stdin) == NULL){
        return 0;
    }

    user_input[0] = toupper((unsigned char)user_input[0]);

    if(user_input[0] != 'N'){
        return 0;
    }

    // get desired difficulty level
    LEVEL level = get_valid_input(
        "Sudoku levels\n 0: Easy\n 1: Medium\n 2: Hard\nEnter the desired level: ",
        EASY,
        HARD
    );

    if(level == -1){
        return 0;
    }

    // initialize game
    sudoku_game game = init_game(level);

    if(game.game_board == NULL){
        fprintf(stderr, "Could not initialize game.\n");
        return 1;
    }

    // generate a complete sudoku board
    printf("\nGenerating Sudoku puzzle...\n");

    if(!solve_sudoku(game.game_board)){
        fprintf(stderr, "Could not generate Sudoku solution.\n");

        free_board(game.game_board);

        return 1;
    }

    // remove cells according to difficulty
    if(generate_puzzle_board(game.game_board, level) == NULL){
        fprintf(stderr, "Could not generate puzzle.\n");

        free_board(game.game_board);

        return 1;
    }

    // mark original clues so they cannot be modified
    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            game.fixed_cells[row][col] = (game.game_board[row][col] != 0);
        }
    }

    // assign game ID
    game.id = stats.games_started + 1;

    // record newly started game
    record_game_started(&stats);

    // start timer when player begins solving
    struct timespec start = start_timer();

    if(play_game(&game)){

        struct timespec end = end_timer();

        double elapsed_time = time_elapsed(start, end);

        printf("\nCongratulations! You solved the Sudoku!\n");
        printf("Completion time: %.2f seconds\n", elapsed_time);

        // record completed game
        record_game_completed(&stats, level, elapsed_time);

    } else{
        printf("\nGame ended without being completed.\n");
    }

    // print updated statistics
    printf("\n");
    print_statistics(&stats);

    // save statistics
    if(!save_statistics(&stats, "stats.dat")){
        fprintf(stderr, "Warning: Could not save statistics.\n");
    }

    // free allocated memory
    free_board(game.game_board);

    return 0;
}
