#ifndef CONNECT4_C_PROJECT_GAME_H
#define CONNECT4_C_PROJECT_GAME_H

#include "types.h"

void init_history(HistoryStack *stack);
int push_move(HistoryStack *stack, Move m);
int pop_move(HistoryStack *stack, Move *out);
void init_game(GameState *state, int game_id, int mode, PlayerProfile p1, PlayerProfile p2, const char *timestamp);
int calculate_player_score(const char board[ROWS][COLS], char symbol);
int apply_move(GameState *state, int col);
int undo_move(GameState *state);
int redo_move(GameState *state);
int get_computer_move(const char board[ROWS][COLS]);
void restart_game(GameState *state);
int evaluate_game_over(const GameState *state);

#endif