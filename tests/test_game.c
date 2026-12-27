#include "game.h"
#include "tests.h"

#include <assert.h>

void test_is_solved(){
 
    int test_board_0[9] = {5,3,4,6,7,8,9,1,2};
    int test_board_1[9] = {6,7,2,1,9,5,3,4,8};
    int test_board_2[9] = {1,9,8,3,4,2,5,6,7};
    int test_board_3[9] = {8,5,9,7,6,1,4,2,3};
    int test_board_4[9] = {4,2,6,8,5,3,7,9,1};
    int test_board_5[9] = {7,1,3,9,2,4,8,5,6};
    int test_board_6[9] = {9,6,1,5,3,7,2,8,4};
    int test_board_7[9] = {2,8,7,4,1,9,6,3,5};
    int test_board_8[9] = {3,4,5,2,8,6,1,7,9};

    int* test_board[9] = {test_board_0, test_board_1, test_board_2, test_board_3, test_board_4, test_board_5, test_board_6, test_board_7, test_board_8};


    assert(is_solved(test_board));
    
    
}

void game_tests_runner(){
    test_is_solved();
}