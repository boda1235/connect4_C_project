#ifndef CONNECT4_C_PROJECT_BOARD_H
#define CONNECT4_C_PROJECT_BOARD_H

#include "types.h"

void generate_board(char board[ROWS][COLS]);
void print_board(const GameState *state);
int is_valid_column(const char board[ROWS][COLS], int col);
int drop_piece(char board[ROWS][COLS], int col, char symbol);
int is_board_full(const char board[ROWS][COLS]);
void clear_cell(char board[ROWS][COLS], int row, int col);

#endif