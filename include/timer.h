
#ifndef TIMER_H
#define TIMER_H

#include <time.h>

/**
 * Records the starting time.
 *
 * Returns the starting time.
 */
struct timespec start_timer(void);

/**
 * Records the ending time.
 *
 * Returns the ending time.
 */
struct timespec end_timer(void);

/**
 * Calculates the time elapsed between two times.
 *
 * Returns the elapsed time in seconds.
 */
double time_elapsed(struct timespec start, struct timespec end);

#endif
