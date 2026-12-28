#include <stdio.h>
#include <string.h>
#include "types.h"
#include "utils.h"
/* Local copies of menu/UI helpers for standalone testing */
void display_main_menu(void) {
printf("\n=====================================\n");
printf("   CONNECT 4 - TOURNAMENT EDITION\n");
printf("=====================================\n");
printf("[1] New Game: Player 1 vs. Player 2 (PvP)\n");
printf("[2] New Game: Player 1 vs. Computer (PvC)\n");
printf("[3] Load Saved Game (Enter Game ID)\n");
printf("[4] Leaderboard & Match History Queries\n");
printf("[5] How to Play & Scoring Rules\n");
printf("[6] Exit Game\n");
}
void display_how_to_play(void) {
printf("\n--- HOW TO PLAY & SCORING ---\n");
printf("Drop pieces in columns [1-7]. Game ends when all 42 cells fill.\n");
printf("4-in-a-row = +100 pts | 5-in-a-row = +150 pts | 6-in-a-row = +200pts\n");
printf("Controls: [1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save| [Q] Quit\n");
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
void display_game_over_banner(const GameState *state, int result) {
printf("\n=====================================\n");
if (result == 1)
printf("GAME OVER! Player 1 (%s) Wins!\n", state->p1.full_name);
else if (result == 2)
printf("GAME OVER! Player 2 (%s) Wins!\n", state->p2.full_name);
else
printf("GAME OVER! It's a Draw!\n");
printf("Final Score -> %s: %d | %s: %d\n",
state->p1.full_name, state->p1.score,
state->p2.full_name, state->p2.score);
printf("=====================================\n");
}
int main(void) {
char ts[MAX_TIMESTAMP];
printf("=== Test 1: Menu & How to Play ===\n");
display_main_menu();
display_how_to_play();
printf("\n=== Test 2: get_current_timestamp ===\n");
get_current_timestamp(ts, sizeof(ts));
printf("Current timestamp: %s\n", ts);
printf("\n=== Test 3: register_player (try invalid input first!) ===\n");
PlayerProfile p1 = register_player(1, 'X');
printf("Registered: %s | Age: %d | Symbol: %c\n",
p1.full_name, p1.age, p1.symbol);
printf("\n=== Test 4: read_int_in_range (Main Menu choice) ===\n");
int choice = read_int_in_range("Please select an option [1-6]: ", 1, 6);
printf("Validated choice: %d\n", choice);
printf("\n=== Test 5: read_game_command (try 'x', then 'u' or '4') ===\n");
char cmd = read_game_command();
printf("Validated command: '%c'\n", cmd);
printf("\n=== Test 6: display_game_over_banner ===\n");
GameState g;
memset(&g, 0, sizeof(g));
g.p1 = p1; g.p1.score = 250;
strncpy(g.p2.full_name, "Computer", MAX_NAME - 1);
g.p2.score = 100;
display_game_over_banner(&g, 1);
printf("\n=== Test 7: pause_screen ===\n");
pause_screen();
return 0;
}