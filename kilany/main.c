#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "types.h"
#include "utils.h"
#include "board.h"
#include "game.h"
#include "storage.h"
#include "leaderboard.h"

int main(void) {
    srand((unsigned int)time(NULL)); // Seed random numbers ONCE per run

    int running = 1;
    while (running) {
        display_main_menu();
        int choice = read_int_in_range("Please select an option [1-6]: ", 1, 6);

        if (choice == 1 || choice == 2) {
            GameState state;
            int mode = (choice == 1) ? MODE_PVP : MODE_PVC;

            PlayerProfile p1 = register_player(1, 'X');
            PlayerProfile p2;
            if (mode == MODE_PVP) {
                p2 = register_player(2, 'O');
            } else {
                memset(&p2, 0, sizeof(p2));
                strncpy(p2.full_name, "Computer", MAX_NAME - 1);
                p2.full_name[MAX_NAME - 1] = '\0';
                p2.age = 0;
                p2.symbol = 'O';
            }

            int game_id = generate_unique_game_id();
            char ts[MAX_TIMESTAMP];
            get_current_timestamp(ts, sizeof(ts));

            init_game(&state, game_id, mode, p1, p2, ts);
            run_game_loop(&state);
        }
        else if (choice == 3) {
            if (!has_saved_games()) {
                printf("No saved games found!\n");
                pause_screen();
            } else {
                int id = read_int_in_range("Enter Game ID to load: ", 1000, 9999);
                GameState state;
                if (load_game_state(id, &state)) {
                    run_game_loop(&state);
                } else {
                    pause_screen();
                }
            }
        }
        else if (choice == 4) {
            run_leaderboard_menu();
        }
        else if (choice == 5) {
            display_how_to_play();
            pause_screen();
        }
        else if (choice == 6) {
            printf("Thanks for playing Connect 4! Goodbye.\n");
            running = 0;
        }
    }

    return 0;
}
