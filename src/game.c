
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>

#include "game.h"
#include "board.h"
#include "solver.h"


sudoku_game init_game(LEVEL level){

    sudoku_game game = {0};

    int** board = init_board();

    if(board == NULL){
        return game;
    }

    game.id = 0;
    game.game_board = board;
    game.level = level;
    game.completed = false;

    return game;
}


int get_valid_input(const char *prompt, int min, int max){

    char buffer[100];
    char *endptr;
    long input;

    while(1){

        printf("%s", prompt);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL){
            return -1;
        }

        // skip input if it exceeds the buffer size
        if(buffer[strlen(buffer) - 1] != '\n' && !feof(stdin)){

            int ch;

            while((ch = getchar()) != '\n' && ch != EOF);

            printf("Input is too long.\n");
            continue;
        }

        errno = 0;
        input = strtol(buffer, &endptr, 10);

        if(endptr == buffer){
            printf("Please enter a valid number.\n");
            continue;
        }

        // skip whitespace after the number
        while(*endptr == ' ' || *endptr == '\t' ||
              *endptr == '\n' || *endptr == '\r'){

            endptr++;
        }

        if(*endptr != '\0'){
            printf("Please enter numbers only.\n");
            continue;
        }

        if(errno == ERANGE || input < INT_MIN || input > INT_MAX){
            printf("Number is too large.\n");
            continue;
        }

        if(input < min || input > max){
            printf("Please enter a number between %d and %d.\n", min, max);
            continue;
        }

        return (int)input;
    }
}


bool play_game(sudoku_game *game){

    if(game == NULL || game->game_board == NULL){
        return false;
    }

    int fill_row;
    int fill_col;
    int fill_num;
    grid_position fill_position;

    while(!is_solved(game->game_board)){

        print_board(game->game_board);

        fill_row = get_valid_input("Enter the row (1-9): ", 1, 9);

        if(fill_row == -1){
            printf("Input ended. Exiting game.\n");
            return false;
        }

        fill_col = get_valid_input("Enter the column (1-9): ", 1, 9);

        if(fill_col == -1){
            printf("Input ended. Exiting game.\n");
            return false;
        }

        fill_num = get_valid_input("Enter the number (1-9): ", 1, 9);

        if(fill_num == -1){
            printf("Input ended. Exiting game.\n");
            return false;
        }

        fill_position.row = fill_row - 1;
        fill_position.col = fill_col - 1;

        // check if the selected square is an original clue
        if(game->fixed_cells[fill_position.row][fill_position.col]){
            printf("You cannot modify an original clue!\n");
            continue;
        }

        // temporarily clear the selected square to validate a replacement
        int previous_value = game->game_board[fill_position.row][fill_position.col];

        game->game_board[fill_position.row][fill_position.col] = 0;

        if(is_valid_move(game->game_board, fill_position, fill_num)){
            fill_square(game->game_board, fill_position, fill_num);
        } else{
            game->game_board[fill_position.row][fill_position.col] = previous_value;
            fprintf(stderr, "Invalid choice!\n");
        }
    }

    game->completed = true;

    return game->completed;
}


bool is_solved(int** board){

    if(board == NULL){
        return false;
    }

    for(int i = 0; i < BOARD_SIZE; i++){

        for(int j = 0; j < BOARD_SIZE; j++){

            grid_position position = {i, j};

            if((board[i][j] == 0) ||
               (!is_valid_move(board, position, board[i][j]))){

                return false;
            }
        }
    }

    return true;
}
