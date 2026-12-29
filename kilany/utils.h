#ifndef CONNECT4_C_PROJECT_UTILS_H
#define CONNECT4_C_PROJECT_UTILS_H

#include "types.h"

void clear_input_buffer(void);
int read_int_in_range(const char *prompt, int min_val, int max_val);
void read_valid_name(const char *prompt, char *dest, int max_len);
void build_full_name(PlayerProfile *player);
void get_current_timestamp(char *buffer, int max_len);
char read_game_command(void);
void pause_screen(void);
void display_main_menu(void);
void display_how_to_play(void);
PlayerProfile register_player(int player_num, char symbol);
void display_game_over_banner(const GameState *state, int result);
void run_game_loop(GameState *state);

#endif