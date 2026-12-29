#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "types.h"
#include <ctype.h>
#include "board.h"
#include "game.h"
#include "storage.h"
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val) {
    char buf[64];
    while (1) {
        if (prompt != NULL) {
            printf("%s%s%s", COLOR_YELLOW, prompt, COLOR_RESET);
            fflush(stdout);
        }
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return min_val;
        }
        if (strchr(buf, '\n') == NULL) {
            clear_input_buffer();
            printf("Input too long. Please enter a valid integer.\n");
            continue;
        }

        char *end = NULL;
        errno = 0;
        long value = strtol(buf, &end, 10);

        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        }

        if (end == buf || *end != '\0' || errno == ERANGE ||
            value < INT_MIN || value > INT_MAX) {
            printf("Invalid input. Please enter a valid integer.\n");
            continue;
            }
        if (value >= min_val && value <= max_val) {
            return (int)value;
        }
        printf("Value out of range. Please enter a value between %d and %d.\n", min_val, max_val);
    }
}

void read_valid_name(const char *prompt, char *dest, int max_len) {
if (dest == NULL || max_len <= 1) {
        return;
    }

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        if (fgets(dest, max_len, stdin) == NULL) {
            dest[0] = '\0';
            return;
        }

        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
            len--;
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        int has_non_space = 0;
        int has_pipe = 0;
        for (size_t i = 0; i < len; i++) {
            if (!isspace((unsigned char)dest[i])) {
                has_non_space = 1;
            }
            if (dest[i] == '|') {
                has_pipe = 1;
            }
        }

        if (!has_non_space) {
            printf("Input cannot be empty. Please try again.\n");
        } else if (has_pipe) {
            printf("Name cannot contain the '|' character. Please try again.\n");
        } else {
            break;
        }
    }
}

void build_full_name(PlayerProfile *player) {
if (player == NULL) {
        return;
    }
    snprintf(player->full_name, sizeof(player->full_name), "%s %s %s",
             player->first_name, player->middle_name, player->last_name);
}

void get_current_timestamp(char *buffer, int max_len) {
    if (buffer == NULL || max_len <= 0) {
        return;
    }
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if (tm_info==NULL){
        buffer[0] = '\0';
        return;
    }
  if ( strftime(buffer, max_len, "%Y-%m-%d %H:%M:%S", tm_info)==0) {
        buffer[0] = '\0';
    }
}
void display_main_menu(void) {

    printf("\n%s                    ===========================================             %s\n",COLOR_YELLOW,COLOR_RESET);
    printf("\n%s                            CONNECT 4 - Tournament  Edition             %s\n",COLOR_YELLOW,COLOR_RESET);
    printf("\n%s                    ===========================================            %s\n",COLOR_YELLOW,COLOR_RESET);
    printf("%s                                    --Main Menu--           %s\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[1]%s New Game (PvP)\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[2]%s New Game (PvC)\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[3]%s Load Saved Game\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[4]%s Leaderboard\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[5]%s How to Play\n",COLOR_BLUE,COLOR_RESET);
    printf("%s[6]%s Exit\n",COLOR_BLUE,COLOR_RESET);
}

void display_how_to_play(void) {
    printf("\n=== HOW TO PLAY (TOURNAMENT EDITION) ===\n");
    printf("1. Drop discs into columns 1-7. Play continues until ALL 42 cells are filled.\n");
    printf("2. Scoring: 4-in-a-row = +100 | 5-in-a-row = +150 | 6-in-a-row = +200.\n");
    printf("3. Highest total score when the board fills wins.\n");
    printf("4. Controls: [1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit\n");
}

char read_game_command(void) {
    char buf[32];
    while (1) {
        printf("Enter command [1-7, U, R, N, S, Q]: ");
        fflush(stdout);

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 'Q';
        }
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[--len] = '\0';
        } else {
            clear_input_buffer();
            printf("Invalid command. Enter a single character: 1-7, U, R, N, S, or Q.\n");
            continue;
        }
        if (len > 0 && buf[len - 1] == '\r') {
            buf[--len] = '\0';
        }

        if (len != 1) {
            printf("Invalid command. Enter a single character: 1-7, U, R, N, S, or Q.\n");
            continue;
        }

        char cmd = (char)toupper((unsigned char)buf[0]);
        if ((cmd >= '1' && cmd <= '7') ||
            cmd == 'U' || cmd == 'R' || cmd == 'N' || cmd == 'S' || cmd == 'Q') {
            return cmd;
            }
        printf("Invalid command. Please enter 1-7, U, R, N, S, or Q.\n");
    }
}

void display_game_over_banner(const GameState *state, int result) {
    if (state == NULL) {
        return;
    }
    printf("\n=== GAME OVER (Game #%d) ===\n", state->game_id);
    printf("%s (%c): %d\n", state->p1.full_name, state->p1.symbol, state->p1.score);
    printf("%s (%c): %d\n", state->p2.full_name, state->p2.symbol, state->p2.score);
    if (result == 1) {
        printf("Winner: %s!\n", state->p1.full_name);
    } else if (result == 2) {
        printf("Winner: %s!\n", state->p2.full_name);
    } else {
        printf("Result: Draw!\n");
    }
}

void run_game_loop(GameState *state) {
    if (state == NULL) {
        return;
    }

    while (1) {
        print_board(state);

        int result = evaluate_game_over(state);
        if (result != 0) {
            display_game_over_banner(state, result);

            int p1_outcome = (result == 1) ? 1 : (result == 2 ? -1 : 0);
            int p2_outcome = (result == 2) ? 1 : (result == 1 ? -1 : 0);
            update_player_profile(&state->p1, p1_outcome);
            if (state->mode == MODE_PVP) {
                update_player_profile(&state->p2, p2_outcome);
            }

            char end_time[MAX_TIMESTAMP];
            get_current_timestamp(end_time, sizeof(end_time));
            append_match_history(state, result, end_time);
            if (state->is_resumed) {
                delete_saved_game(state->game_id);
            }
            pause_screen();
            return;
        }

        if (state->mode == MODE_PVC && state->current_turn == 2) {
            int comp_col = get_computer_move(state->board);
            if (comp_col >= 0) {
                printf("Computer drops in column %d.\n", comp_col + 1);
                apply_move(state, comp_col);
            }
            continue;
        }

        char cmd = read_game_command();
        if (cmd >= '1' && cmd <= '7') {
            if (!apply_move(state, cmd - '1')) {
                printf("Column %c is full. Choose another column.\n", cmd);
            }
        } else if (cmd == 'U') {
            if (!undo_move(state)) {
                printf("Nothing to undo.\n");
            }
        } else if (cmd == 'R') {
            if (!redo_move(state)) {
                printf("Nothing to redo.\n");
            }
        } else if (cmd == 'N') {
            restart_game(state);
            printf("Game restarted.\n");
        } else if (cmd == 'S') {
            if (save_game_state(state)) {
                printf("Game saved as game_%d.txt.\n", state->game_id);
            }
        } else if (cmd == 'Q') {
            return;
        }
    }
}

PlayerProfile register_player(int player_num, char symbol) {
    PlayerProfile p;
    memset(&p, 0, sizeof(p));
    printf("\n--- Register Player %d (%c) ---\n", player_num, symbol);
    read_valid_name("First Name: ", p.first_name, sizeof(p.first_name));
    read_valid_name("Middle Name: ", p.middle_name, sizeof(p.middle_name));
    read_valid_name("Last Name: ", p.last_name, sizeof(p.last_name));
    build_full_name(&p);
    p.age = read_int_in_range("Age (5-120): ", 5, 120);
    p.symbol = symbol;
    return p;
}
void pause_screen(void) {
    printf("Press Enter to continue...");
    fflush(stdout);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
