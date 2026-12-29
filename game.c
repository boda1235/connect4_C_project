#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "board.h"

void init_history(HistoryStack *stack)
{
    if (stack == NULL) return;
    stack->top=-1;
}// Done

int push_move(HistoryStack *stack, Move m) {
    if (stack == NULL) return 0;
    if (stack->top >= MAX_CELLS - 1) {
        return 0;
    }
    stack->top++;
    stack->moves[stack->top] = m;
    return 1;
}// Done

int pop_move(HistoryStack *stack, Move *out) {

    if (stack == NULL || out == NULL || stack->top < 0) return 0;
    *out = stack->moves[stack->top];
    stack->top--;
    return 1;
}// Done

void init_game(GameState *state, int game_id, int mode, PlayerProfile p1, PlayerProfile p2, const char *timestamp) {
    if (state == NULL) return;
    if (timestamp == NULL) {
        strncpy(state->start_time, "1970-01-01 00:00:00", MAX_TIMESTAMP - 1);
    }else
        strncpy(state->start_time, timestamp, MAX_TIMESTAMP - 1);
    state->start_time[MAX_TIMESTAMP - 1] = '\0';
    state->game_id = game_id;
    state->mode=mode;
    state->current_turn=1;
    state->move_count=0;
    state->p1 = p1;
    state->p2 = p2;
    state->p1.score=0;
    state->p2.score=0;
    state->is_resumed=0;
    generate_board(state->board);
    init_history(&state->undo_stack);
    init_history(&state->redo_stack);
}// Done

int calculate_player_score(const char board[ROWS][COLS], char symbol) {
    int flag = 0, score = 0;

    for (int i = 0; i < ROWS; i++) {
        flag = 0;
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }
    for (int j = 0; j < COLS; j++) {
        flag = 0;
        for (int i = 0; i < ROWS; i++) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }
    for (int start_r = 0; start_r < ROWS; start_r++) {
        flag = 0;
        for (int i = start_r, j = 0; i < ROWS && j < COLS; i++, j++) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }
    for (int start_c = 1; start_c < COLS; start_c++) {
        flag = 0;
        for (int i = 0, j = start_c; i < ROWS && j < COLS; i++, j++) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }
    for (int start_r = 0; start_r < ROWS; start_r++) {
        flag = 0;
        for (int i = start_r, j = COLS - 1; i < ROWS && j >= 0; i++, j--) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }
    for (int start_c = COLS - 2; start_c >= 0; start_c--) {
        flag = 0;
        for (int i = 0, j = start_c; i < ROWS && j >= 0; i++, j--) {
            if (board[i][j] == symbol)
                flag++;
            else flag = 0;
            if (flag == 4)
                score += 100;
            if (flag == 5)
                score += 150 - 100;
            if (flag == 6)
                score += 200 - 150;
        }
    }

    return score;
}// Done

int apply_move(GameState *state, int col) {
    PlayerProfile player = state->current_turn == 1 ? state->p1 : state->p2;
    int row = drop_piece(state->board, col, player.symbol);
    if (row == -1)
        return 0;
    state->move_count++;
    state->current_turn = state->current_turn ==1 ? 2 : 1;
    state->undo_stack.top++;
    state->undo_stack.moves[state->undo_stack.top].symbol = player.symbol;
    state->undo_stack.moves[state->undo_stack.top].col = col;
    state->undo_stack.moves[state->undo_stack.top].row = row;
    state->undo_stack.moves[state->undo_stack.top].player = player.symbol=='X' ? 1 : 2;
    state->p1.score = calculate_player_score(state->board, state->p1.symbol);
    state->p2.score = calculate_player_score(state->board, state->p2.symbol);
    init_history(&state->redo_stack);
    return 1;
}// Done

int undo_move(GameState *state) {
    if (state == NULL || state->undo_stack.top<0)
        return 0;

    if (state->mode==MODE_PVP) {
        state->redo_stack.top++;
        state->redo_stack.moves[state->redo_stack.top] = state->undo_stack.moves[state->undo_stack.top];
        clear_cell(state->board, state->undo_stack.moves[state->undo_stack.top].row, state->undo_stack.moves[state->undo_stack.top].col);
        state->undo_stack.top--;
        state->move_count--;
        state->p1.score = calculate_player_score(state->board,state->p1.symbol);
        state->p2.score = calculate_player_score(state->board,state->p2.symbol);
        state->current_turn = state->current_turn == 1 ? 2 : 1;
    }
    //pvc
    else if (state->mode == MODE_PVC) {
        state->redo_stack.top++;
        state->redo_stack.moves[state->redo_stack.top] = state->undo_stack.moves[state->undo_stack.top];
        clear_cell(state->board, state->undo_stack.moves[state->undo_stack.top].row, state->undo_stack.moves[state->undo_stack.top].col);
        state->undo_stack.top--;
        state->move_count--;
        if (state->undo_stack.top>=0)
        {
            state->redo_stack.top++;
            state->redo_stack.moves[state->redo_stack.top] = state->undo_stack.moves[state->undo_stack.top];
            clear_cell(state->board, state->undo_stack.moves[state->undo_stack.top].row, state->undo_stack.moves[state->undo_stack.top].col);
            state->undo_stack.top--;
            state->move_count--;
        }
        state->p1.score = calculate_player_score(state->board, state->p1.symbol);
        state->p2.score = calculate_player_score(state->board, state->p2.symbol);
        if (state->undo_stack.top >= 0) {
            state->current_turn = (state->undo_stack.moves[state->undo_stack.top].player == 1) ? 2 : 1;
        } else {
            state->current_turn = 1;
        }
    }
    return 1;
}// Done

int redo_move(GameState *state) {
    if (state == NULL || state->redo_stack.top<0)
        return 0;

    if (state->mode==MODE_PVP) {
        state->undo_stack.top++;
        state->undo_stack.moves[state->undo_stack.top] = state->redo_stack.moves[state->redo_stack.top];
        drop_piece(state->board, state->redo_stack.moves[state->redo_stack.top].col, state->redo_stack.moves[state->redo_stack.top].symbol);
        state->redo_stack.top--;
        state->move_count++;
        state->p1.score = calculate_player_score(state->board,state->p1.symbol);
        state->p2.score = calculate_player_score(state->board,state->p2.symbol);
        state->current_turn = state->current_turn == 1 ? 2 : 1;
    }
    //pvc
    else if (state->mode == MODE_PVC) {
        state->undo_stack.top++;
        state->undo_stack.moves[state->undo_stack.top] = state->redo_stack.moves[state->redo_stack.top];
        drop_piece(state->board, state->redo_stack.moves[state->redo_stack.top].col, state->redo_stack.moves[state->redo_stack.top].symbol);
        state->redo_stack.top--;
        state->move_count++;
        if (state->redo_stack.top>=0)
        {
            state->undo_stack.top++;
            state->undo_stack.moves[state->undo_stack.top] = state->redo_stack.moves[state->redo_stack.top];
            drop_piece(state->board, state->redo_stack.moves[state->redo_stack.top].col, state->redo_stack.moves[state->redo_stack.top].symbol);
            state->redo_stack.top--;
            state->move_count++;
        }
        state->p1.score = calculate_player_score(state->board,state->p1.symbol);
        state->p2.score = calculate_player_score(state->board,state->p2.symbol);
        state->current_turn = (state->undo_stack.top >= 0 &&
                               state->undo_stack.moves[state->undo_stack.top].player == 1) ? 2 : 1;
    }
    return 1;
}// Done

int get_computer_move(const char board[ROWS][COLS]) {
    if (is_board_full(board))
        return -1;
    while (1) {
        int col = rand() % COLS;
        if (is_valid_column(board, col)) {
            return col;
        }
    }
}// Done

void restart_game(GameState *state) {
    if (state == NULL) return;
    state->current_turn=1;
    state->undo_stack.top=-1;
    state->redo_stack.top=-1;
    state->move_count=0;
    state->p1.score=0;
    state->p2.score=0;
    for (int i=0;i<ROWS;i++)
        for (int j=0;j<COLS;j++)
            clear_cell(state->board, i, j);

}// Done

int evaluate_game_over(const GameState *state) {
    if (state == NULL || !is_board_full(state->board)) return 0;
    int p1_score = calculate_player_score(state->board, state->p1.symbol);
    int p2_score = calculate_player_score(state->board, state->p2.symbol);
    if (p1_score >p2_score) {
        return 1;
    }
    else if (p1_score <p2_score) {
        return 2;
    }
    else
        return 3;
}// Done