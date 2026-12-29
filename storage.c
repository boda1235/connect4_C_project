#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "utils.h"

int is_game_id_used(int game_id) {
    char filename[32];
    snprintf(filename, sizeof(filename), "game_%d.txt", game_id);
    FILE *saved = fopen(filename, "r");
    if (saved != NULL) {
        fclose(saved);
        return 1;
    }

    FILE *f1 = fopen("match_history.txt", "r");
    if (f1 == NULL) {
        return 0;
    }
    char line[512];
    int gamecheck;
    while (fgets(line, sizeof(line), f1) != NULL) {
        if (sscanf(line, "%d", &gamecheck) == 1 && gamecheck == game_id) {
            fclose(f1);
            return 1;
        }
    }
    fclose(f1);
    return 0;
}
int generate_unique_game_id() {
    int game_id;
    do {
        game_id = 1000 + rand() % 9000;
    } while (is_game_id_used(game_id));
    return game_id;
}
int save_game_state(const GameState *state) {
    if (state == NULL) { return 0; }
    if (state->move_count == 0) {
        printf("Cannot save an empty game. Make at least one move first\n");
        return 0;
    } else {
        char filename[32];
        snprintf(filename, sizeof(filename), "game_%d.txt", state->game_id);
        FILE *f1 = fopen(filename, "w");
        if (f1 == NULL) { return 0; }

        char current_time[32];
        get_current_timestamp(current_time, (int)sizeof(current_time));
        if (current_time[0] == '\0') {
            snprintf(current_time, sizeof(current_time), "%s", state->start_time);
        }

        fprintf(f1, "GAME_ID: %d\n", state->game_id);
        fprintf(f1, "TIMESTAMP: %s\n", current_time);
        if (state->mode == MODE_PVP) {
            fprintf(f1, "MODE: PvP\n");
        } else { fprintf(f1, "MODE: PvC\n"); }
        fprintf(f1, "TURN: %d\n", state->current_turn);
        fprintf(f1, "PLAYER1_NAME: %s\n", state->p1.full_name);
        fprintf(f1, "PLAYER1_SCORE: %d\n", state->p1.score);
        fprintf(f1, "PLAYER2_NAME: %s\n", state->p2.full_name);
        fprintf(f1, "PLAYER2_SCORE: %d\n", state->p2.score);
        fprintf(f1, "BOARD:\n");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (state->board[i][j] == 'X' || state->board[i][j] == 'O') {
                    fprintf(f1, "%c", state->board[i][j]);
                } else {
                    fprintf(f1, ".");
                }
                if (j < COLS - 1) {
                    fprintf(f1, " ");
                }
            }
            fprintf(f1, "\n");
        }
        fclose(f1);
        return 1;
    }
}

int has_saved_games() {
    char filename[32];
    for (int i = 1000; i <= 9999; i++) {
        snprintf(filename, sizeof(filename), "game_%d.txt", i);
        FILE *f1 = fopen(filename, "r");
        if (f1 != NULL) {
            fclose(f1);
            {
                return 1;
            }
        }
    }
    return 0;
}
int load_game_state(int game_id, GameState *state) {
    if (state == NULL) { return 0; }

    char filename2[32];
    char line[512];
    char mode_str[8];
    int gamecheck;

    FILE *f1 = fopen("match_history.txt", "r");
    if (f1 != NULL) {
        while (fgets(line, sizeof(line), f1) != NULL) {
            if (sscanf(line, "%d", &gamecheck) == 1 && gamecheck == game_id) {
                fclose(f1);
                printf("Error: Game ID #%d has already finished and cannot be loaded.\n", game_id);
                return 0;
            }
        }
        fclose(f1);
    }

    snprintf(filename2, sizeof(filename2), "game_%d.txt", game_id);
    FILE *f2 = fopen(filename2, "r");
    if (f2 == NULL) { return 0; }

    memset(state, 0, sizeof(*state));
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            state->board[r][c] = ' ';
        }
    }
    state->move_count = 0;
    int has_id = 0, has_turn = 0, has_mode = 0, board_rows = 0;
    while (fgets(line, sizeof(line), f2) != NULL) {
        if (sscanf(line, "GAME_ID: %d", &state->game_id) == 1) { has_id = 1; }
        if (sscanf(line, "TURN: %d", &state->current_turn) == 1) { has_turn = 1; }
        sscanf(line, "TIMESTAMP: %31[^\r\n]", state->start_time);
        if (sscanf(line, "MODE: %7s", mode_str) == 1) {
            if (strcmp(mode_str, "PvP") == 0) { state->mode = MODE_PVP; has_mode = 1; }
            else if (strcmp(mode_str, "PvC") == 0) { state->mode = MODE_PVC; has_mode = 1; }
        }
        sscanf(line, "PLAYER1_NAME: %99[^\r\n]", state->p1.full_name);
        sscanf(line, "PLAYER1_SCORE: %d", &state->p1.score);
        sscanf(line, "PLAYER2_NAME: %99[^\r\n]", state->p2.full_name);
        sscanf(line, "PLAYER2_SCORE: %d", &state->p2.score);

        if (strncmp(line, "BOARD:", 6) == 0) {
            for (int r = 0; r < ROWS && fgets(line, sizeof(line), f2) != NULL; r++) {
                int c = 0;
                for (int k = 0; line[k] != '\0' && c < COLS; k++) {
                    if (line[k] == 'X' || line[k] == 'O') {
                        state->board[r][c] = line[k];
                        state->move_count++;
                        c++;
                    } else if (line[k] == '.') {
                        state->board[r][c] = ' ';
                        c++;
                    }
                }
                if (c == COLS) { board_rows++; }
            }
        }
    }
    fclose(f2);
    if (!has_id || state->game_id != game_id || !has_mode ||
        !has_turn || (state->current_turn != 1 && state->current_turn != 2) ||
        board_rows != ROWS) {
        printf("Error: Save file %s is empty or corrupted.\n", filename2);
        return 0;
        }

    state->p1.symbol = 'X';
    state->p2.symbol = 'O';
    state->undo_stack.top = -1;
    state->redo_stack.top = -1;
    state->is_resumed = 1;


    return 1;
}
int delete_saved_game(int game_id) {
    char filename[32];
    snprintf(filename, sizeof(filename), "game_%d.txt", game_id);

    if (remove(filename) == 0) {
        return 1;
    }
    return 0;
}
int update_player_profile(const PlayerProfile *p, int outcome) {
    if (p == NULL) { return 0; }
    PlayerProfile ps[MAX_PLAYERS];
    char line[512];
    int count = 0;
    FILE *f1 = fopen("players.txt", "r");
    if (f1 != NULL) {
        while (fgets(line, sizeof(line), f1) != NULL && count < MAX_PLAYERS) {
            if (sscanf(line, "%99[^|]|%d|%d|%d|%d|%d|%d",
                       ps[count].full_name,
                       &ps[count].age,
                       &ps[count].matches_played,
                       &ps[count].wins,
                       &ps[count].losses,
                       &ps[count].draws,
                       &ps[count].highest_score) == 7) { count++; }
        }
        fclose(f1);
    }
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(ps[i].full_name, p->full_name) == 0) {
            ps[i].matches_played++;
            if (p->score > ps[i].highest_score) { ps[i].highest_score = p->score; }
            if (outcome == -1) { ps[i].losses++; }
            if (outcome == 0) { ps[i].draws++; }
            if (outcome == 1) { ps[i].wins++; }
            break;
        } else index++;
    }
    if (index == count && count < MAX_PLAYERS) {
        ps[count] = *p;
        ps[count].matches_played = 1;
        ps[count].wins = 0;
        ps[count].losses = 0;
        ps[count].draws = 0;
        if (outcome == -1) { ps[count].losses = 1; }
        if (outcome == 0) { ps[count].draws = 1; }
        if (outcome == 1) { ps[count].wins = 1; }
        ps[count].highest_score = p->score;
        count++;
    }
    FILE *f2 = fopen("players.txt", "w");
    if (f2 == NULL) { return 0; }
    for (int i = 0; i < count; i++) {
        fprintf(f2, "%s|%d|%d|%d|%d|%d|%d\n", ps[i].full_name, ps[i].age, ps[i].matches_played,
                ps[i].wins, ps[i].losses, ps[i].draws, ps[i].highest_score);
    }
    fclose(f2);
    return 1;
}
int append_match_history(const GameState *state, int result, const char *end_time) {
    if (state == NULL || end_time == NULL) { return 0; }
    FILE *f1 = fopen("match_history.txt", "a");
    if (f1 == NULL) { return 0; }
    char mode_str[8];
    if (state->mode == MODE_PVP) { strcpy(mode_str, "PvP"); } else { strcpy(mode_str, "PvC"); }
    char outcome[32];
    if (result == 1) { strcpy(outcome, "Player 1 Win"); } else if (
        result == 2) { strcpy(outcome, "Player 2 Win"); } else { strcpy(outcome, "Draw"); }
    fprintf(f1, "%d|%s|%s|%s|%d|%s|%d|%s\n",
            state->game_id,
            end_time,
            mode_str,
            state->p1.full_name,
            state->p1.score,
            state->p2.full_name,
            state->p2.score,
            outcome);
    fclose(f1);
    return 1;
}
