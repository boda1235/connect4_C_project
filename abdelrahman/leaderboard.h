#ifndef CONNECT4_C_PROJECT_LEADERBOARD_H
#define CONNECT4_C_PROJECT_LEADERBOARD_H

#include "types.h"

int load_all_players(PlayerProfile players[], int max_players);
int load_all_matches(MatchRecord matches[], int max_matches);
void sort_players_leaderboard(PlayerProfile players[], int count);
void print_top_players_leaderboard(void);
void print_player_search(const char *target_name);
void print_highest_score_record(void);
void print_recent_matches(const char *date_filter);
void run_leaderboard_menu(void);

#endif