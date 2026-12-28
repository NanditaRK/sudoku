
#ifndef STATS_H
#define STATS_H

#include "game.h"

typedef struct{
    int games_started;
    int games_completed;

    int easy_games;
    int medium_games;
    int hard_games;

    double total_easy_time;
    double total_medium_time;
    double total_hard_time;

} game_statistics;

/**
 * Initializes all statistics to zero.
 */
void init_statistics(game_statistics *stats);

/**
 * Records a newly started game.
 */
void record_game_started(game_statistics *stats);

/**
 * Records a successfully completed game.
 */
void record_game_completed(game_statistics *stats, LEVEL level, double elapsed_time);

/**
 * Prints the current statistics.
 */
void print_statistics(const game_statistics *stats);

/**
 * Saves statistics to a file.
 */
int save_statistics(const game_statistics *stats, const char *filename);

/**
 * Loads statistics from a file.
 */
int load_statistics(game_statistics *stats, const char *filename);

#endif
