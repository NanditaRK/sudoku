#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <limits.h>

#include "game.h"
#include "board.h"
#include "solver.h"


int get_valid_input(const char *prompt){
    char buffer[100];
    char *endptr;
    long input;

    while(1){
        printf("%s", prompt);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL){
            return -1; // EOF or input error
        }

        errno = 0;
        input = strtol(buffer, &endptr, 10);

        if(endptr == buffer) {
            printf("Please enter a valid number.\n");
            continue;
        }

        // skip whitespace after the number
        while(*endptr == ' ' || *endptr == '\t' || *endptr == '\n' || *endptr == '\r'){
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

        if(input < 1 || input > 9){
            printf("Please enter a number between 1 and 9.\n");
            continue;
        }

        return (int)input;
    }
}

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

    int retry = false;

    while(!is_solved(game.game_board) || retry == true){
        print_board(game.game_board);
        
        fill_row = get_valid_input("Enter the row (1-9): ");
        fill_col = get_valid_input("Enter the column (1-9): ");
        fill_num = get_valid_input("Enter the number (1-9): ");

        if(fill_row == -1 || fill_col == -1 || fill_num == -1){
            printf("Input ended. Exiting game.\n");
            break;
        }
       
        fill_position.row = fill_row - 1;
        fill_position.col = fill_col - 1;

        if(is_valid_move(game.game_board, fill_position, fill_num)){
            fill_square(game.game_board, fill_position, fill_num);
        } else{
            fprintf(stderr, "Invalid choice!\n");
        }

    }

    return 0;
}