#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "types.h"
#include "board.h"
#include "game.h"
static PlayerProfile make_player(const char *name, int age, char sym) {
    PlayerProfile p;
    memset(&p, 0, sizeof(p));
    strncpy(p.full_name, name, MAX_NAME - 1);

    p.age = age;
    p.symbol = sym;
    return p;
}
int main(void) {
    srand((unsigned int)time(NULL));
    GameState g;
    PlayerProfile p1 = make_player("Ahmed M. Hassan", 19, 'X');
    PlayerProfile p2 = make_player("Sara K. Mahmoud", 19, 'O');
    printf("=== Test 1: init_game & generate_board ===\n");
    init_game(&g, 1001, MODE_PVP, p1, p2, "2026-12-25 13:00:00");
    printf("Board full? %d (expected 0)\n", is_board_full(g.board));
    printf("Col 0 valid? %d, Col 7 valid? %d (expected 1, 0)\n",
           is_valid_column(g.board, 0), is_valid_column(g.board, 7));
    printf("\n=== Test 2: apply_move (building 4-in-a-row for X) ===\n");
    apply_move(&g, 0); /* X */ apply_move(&g, 0); /* O */
    apply_move(&g, 1); /* X */ apply_move(&g, 1); /* O */
    apply_move(&g, 2); /* X */ apply_move(&g, 2); /* O */
    apply_move(&g, 3); /* X -> 4 in a row! */
    print_board(&g);
    printf("Scores after 4-chain: P1=%d (exp 100), P2=%d (exp 0)\n",
           g.p1.score, g.p2.score);
    printf("\n=== Test 3: undo_move & redo_move (PvP) ===\n");
    undo_move(&g);
    printf("After Undo: P1=%d (exp 0), moves=%d (exp 6)\n", g.p1.score,
g.move_count);
    redo_move(&g);
    printf("After Redo: P1=%d (exp 100), moves=%d (exp 7)\n", g.p1.score,
g.move_count);
    printf("\n=== Test 4: Extending to 5-in-a-row (full value +150) ===\n");
    apply_move(&g, 6); /* O */
    apply_move(&g, 4); /* X -> 5 in a row! */
    printf("P1 score after 5-chain: %d (expected 150)\n",
           calculate_player_score(g.board, 'X'));
    printf("\n=== Test 5: Direct drop_piece & clear_cell ===\n");
    int row = drop_piece(g.board, 5, 'O');
    printf("Dropped O at (row=%d, col=5)\n", row);
    clear_cell(g.board, row, 5);
    printf("\n=== Test 6: PvC get_computer_move & double undo ===\n");
    restart_game(&g);
    g.mode = MODE_PVC;
    apply_move(&g, 3); /* Human */
    int comp_col = get_computer_move(g.board);
    printf("Computer chose col %d\n", comp_col);
    apply_move(&g, comp_col); /* Computer */
    printf("Moves before PvC undo: %d (exp 2)\n", g.move_count);
    undo_move(&g);
printf("Moves after PvC undo: %d (exp 0)\n", g.move_count);
redo_move(&g);
printf("Moves after PvC redo: %d (exp 2)\n", g.move_count);
printf("\n=== Test 7: evaluate_game_over & HistoryStack ===\n");
HistoryStack st;
Move out;
init_history(&st);
Move sample = {5, 0, 1, 'X'};
push_move(&st, sample);
printf("Popped move col=%d (exp 0)\n", pop_move(&st, &out) ? out.col : -1);
printf("Ongoing eval: %d (expected 0)\n", evaluate_game_over(&g));
return 0;
}
