#include "board.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_board(char board[ROWS][COLS])
{
    for (int i=0;i<ROWS;i++)
        for (int j=0;j<COLS;j++)
            board[i][j]=' ';
} //Done

void print_board(const GameState *state)
{
    printf("%s%sConnect 4   |   Game ID: %d    |    Mode: %s%s\n",BG_GRAY,COLOR_WHITE,state->game_id, state->mode == MODE_PVP ? "PvP" : "PvC",COLOR_RESET);
    printf("%sPlayer 1 (%c) %s (Age:%d)            Score: %d%s\n",COLOR_BLUE,state->p1.symbol,state->p1.full_name, state->p1.age, state->p1.score,COLOR_RESET);
    printf("%sPlayer 2 (%c) %s (Age:%d)            Score: %d%s\n",COLOR_BLUE,state->p2.symbol,state->p2.full_name, state->p2.age, state->p2.score,COLOR_RESET);
    printf("%sCurrent Turn: %s [%c]%s\n",COLOR_YELLOW,state->current_turn == 1 ? state->p1.full_name : state->p2.full_name,state->current_turn == 1 ? state->p1.symbol : state->p2.symbol,COLOR_RESET);
    printf("  1   2   3   4   5   6   7  \n");
    for (int i=0;i<ROWS;i++) {
        printf("%s+---+---+---+---+---+---+---+%s\n",COLOR_RED,COLOR_RESET);
        for (int j=0;j<COLS;j++)
        {
            printf("%s|%s",COLOR_RED,COLOR_RESET);
            printf("%s %c %s",COLOR_WHITE,state->board[i][j],COLOR_RESET);
        }
        printf("%s|%s",COLOR_RED,COLOR_RESET);
        printf("\n");
    }
    printf("%s+---+---+---+---+---+---+---+%s\n",COLOR_RED,COLOR_RESET);
    printf("%s%s[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit%s\n",BG_GRAY,COLOR_GREEN,COLOR_RESET);
} // Done

int is_valid_column(const char board[ROWS][COLS], int col)
{
    if (col>=0 && col<COLS && board [0][col]==' ')
        return 1;
    else
        return 0;
}// Done

int drop_piece(char board[ROWS][COLS], int col, char symbol)
{
    if (!is_valid_column(board, col))
        return -1;
    else {
        for (int i=ROWS-1;i>=0;i--)
            if (board[i][col]==' ')
            {
                board[i][col]=symbol;
                return i;
            }
    }
}// Done

int is_board_full(const char board[ROWS][COLS])
{
    for (int i=0;i<COLS;i++)
        if (board[0][i]==' ')
            return 0;
    return 1;
}// Done

void clear_cell(char board[ROWS][COLS], int row, int col)
{
    if (row>=0 && row<ROWS && col>=0 && col<COLS)
        board[row][col]=' ';
} // Done