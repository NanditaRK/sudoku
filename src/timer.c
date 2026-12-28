
#include <time.h>
#include "timer.h"

struct timespec start_timer(){

    struct timespec start;
    clock_gettime(CLOCK_MONOTONIC, &start);

    return start;
}


struct timespec end_timer(){

    struct timespec end;
    clock_gettime(CLOCK_MONOTONIC, &end);

    return end;
}


double time_elapsed(struct timespec start, struct timespec end){

    double time_diff = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    return time_diff;
}
