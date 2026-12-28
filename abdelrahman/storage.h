#ifndef CONNECT4_C_PROJECT_STORAGE_H
#define CONNECT4_C_PROJECT_STORAGE_H

#include "types.h"

int is_game_id_used(int game_id);
int generate_unique_game_id(void);
int save_game_state(const GameState *state);
int has_saved_games(void);
int load_game_state(int game_id, GameState *state);
int delete_saved_game(int game_id);
int update_player_profile(const PlayerProfile *p, int outcome);
int append_match_history(const GameState *state, int result, const char *end_time);

#endif