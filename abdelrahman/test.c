#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "types.h"
#include "storage.h"
#include "leaderboard.h"
int main(void) {
    srand((unsigned int)time(NULL));
    GameState g, loaded;
    memset(&g, 0, sizeof(g));
    memset(&loaded, 0, sizeof(loaded));
    printf("=== Test 1: generate_unique_game_id ===\n");
    int id = generate_unique_game_id();
printf("Generated ID: %d | Already used? %d (exp 0)\n", id, 
is_game_id_used(id));
/* Setup empty game */
g.game_id = id; g.mode = MODE_PVP; g.current_turn = 1; g.move_count = 0;
strncpy(g.start_time, "2026-12-25 13:15:00", MAX_TIMESTAMP - 1);
strncpy(g.p1.full_name, "Ahmed M. Hassan", MAX_NAME - 1);
g.p1.age = 19; g.p1.symbol = 'X'; g.p1.score = 150;
strncpy(g.p2.full_name, "Sara K. Mahmoud", MAX_NAME - 1);
g.p2.age = 19; g.p2.symbol = 'O'; g.p2.score = 100;
for (int r = 0; r < ROWS; r++)
for (int c = 0; c < COLS; c++) g.board[r][c] = ' ';
printf("\n=== Test 2: save_game_state empty guard ===\n");
printf("Save empty result: %d (expected 0)\n", save_game_state(&g));
printf("\n=== Test 3: save_game_state, has_saved_games, load_game_state ===\n");
g.board[5][0] = 'X'; g.board[5][1] = 'O'; g.move_count = 2;
printf("Save non-empty result: %d (exp 1)\n", save_game_state(&g));
printf("has_saved_games(): %d (exp 1)\n", has_saved_games());
printf("Load ID %d result: %d (exp 1)\n", id, load_game_state(id, &loaded));
printf("Loaded P1: %s (%d), turn=%d, moves=%d, resumed=%d\n",
loaded.p1.full_name, loaded.p1.score, loaded.current_turn,
loaded.move_count, loaded.is_resumed);
printf("\n=== Test 4: update_player_profile & append_match_history ===\n");
update_player_profile(&g.p1, 1);  /* Win */
update_player_profile(&g.p2, -1); /* Loss */
append_match_history(&g, 1, "2026-12-25 13:20:00");
delete_saved_game(id);
printf("Reload finished ID %d result: %d (exp 0)\n", id, load_game_state(id, 
&loaded));
printf("\n=== Test 5: Leaderboard & Queries ===\n");
PlayerProfile players[MAX_PLAYERS];
MatchRecord matches[MAX_MATCHES];
int pcount = load_all_players(players, MAX_PLAYERS);
int mcount = load_all_matches(matches, MAX_MATCHES);
printf("Loaded %d player(s), %d match(es)\n", pcount, mcount);
sort_players_leaderboard(players, pcount);
print_top_players_leaderboard();
print_player_search("Ahmed M. Hassan");
print_highest_score_record();
print_recent_matches(NULL);          
/* Last 5 */
print_recent_matches("25/12/2026");  /* Filter by date */
return 0;
}
