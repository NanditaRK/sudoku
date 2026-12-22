#include <assert.h>
#include <stdio.h> 

#include "solver.h"

void test_shuffle_digits(){

    int* nums = shuffle_digits(9);

    for(int i = 0; i < 9; i++){
        printf("%d ", nums[i]);
    }
}

int main(void){
    test_shuffle_digits();
    return 0;
}