
#include <stdio.h>
#include "stats.h"

void init_statistics(game_statistics *stats){

    stats->games_started = 0;
    stats->games_completed = 0;

    stats->easy_games = 0;
    stats->medium_games = 0;
    stats->hard_games = 0;

    stats->total_easy_time = 0.0;
    stats->total_medium_time = 0.0;
    stats->total_hard_time = 0.0;
}


void record_game_started(game_statistics *stats){

    stats->games_started++;
}


void record_game_completed(game_statistics *stats, LEVEL level, double elapsed_time){

    stats->games_completed++;

    switch(level){
        case EASY:
            stats->easy_games++;
            stats->total_easy_time += elapsed_time;
            break;
        case MEDIUM:
            stats->medium_games++;
            stats->total_medium_time += elapsed_time;
            break;
        case HARD:
            stats->hard_games++;
            stats->total_hard_time += elapsed_time;
            break;
        default:
            break;
    }
}


void print_statistics(const game_statistics *stats){

    printf("Game statistics\n");

    printf("Games started: %d\n", stats->games_started);
    printf("Games completed: %d\n", stats->games_completed);

    printf("Average completion times:\n");

    if(stats->easy_games > 0){
        printf("Easy:   %.2f seconds\n", stats->total_easy_time / stats->easy_games);
    } else{
        printf("Easy:   No games completed yet\n");
    }

    if(stats->medium_games > 0){
        printf("Medium: %.2f seconds\n", stats->total_medium_time / stats->medium_games);
    } else{
        printf("Medium: No games completed yet\n");
    }

    if(stats->hard_games > 0){
        printf("Hard:   %.2f seconds\n", stats->total_hard_time / stats->hard_games);
    } else{
        printf("Hard:   No games completed yet\n");
    }
}


int save_statistics(const game_statistics *stats, const char *filename){

    FILE *file = fopen(filename, "wb");

    if(file == NULL){
        return 0;
    }

    size_t written = fwrite(stats, sizeof(game_statistics), 1, file);

    fclose(file);

    return written == 1;
}


int load_statistics(game_statistics *stats, const char *filename){

    FILE *file = fopen(filename, "rb");

    if(file == NULL){
        return 0;
    }

    game_statistics loaded;

    size_t read = fread(&loaded, sizeof(game_statistics), 1, file);

    fclose(file);

    if(read == 1){
        *stats = loaded;
        return 1;
    }

    return 0;
}
