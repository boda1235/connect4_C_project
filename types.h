#ifndef TYPES_H
#define TYPES_H

/* Board & Buffer Limits */
#define ROWS 6
#define COLS 7
#define MAX_CELLS 42
#define MAX_NAME 100
#define MAX_TIMESTAMP 32
#define MAX_PLAYERS 500
#define MAX_MATCHES 1000

/* ANSI Console Colors */
#define COLOR_RESET  "\033[0m"
#define COLOR_BLUE   "\033[1;34m"
#define COLOR_RED    "\033[1;31m"
#define COLOR_WHITE  "\033[1;37m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_GREEN  "\033[1;32m"
#define BG_GRAY "\033[100m"

/* Game Modes */
#define MODE_PVP 1
#define MODE_PVC 2

typedef struct {
    char first_name[40];
    char middle_name[40];
    char last_name[40];
    char full_name[MAX_NAME];
    int age;
    char symbol;       /* 'X' for Player 1, 'O' for Player 2 / Computer */
    int score;
    int matches_played;
    int wins;
    int losses;
    int draws;
    int highest_score;
} PlayerProfile;

typedef struct {
    int row;
    int col;
    int player;        /* 1 or 2 */
    char symbol;       /* 'X' or 'O' */
} Move;

typedef struct {
    Move moves[MAX_CELLS];
    int top;           /* -1 when empty */
} HistoryStack;

typedef struct {
    int game_id;
    int mode;          /* MODE_PVP or MODE_PVC */
    int current_turn;  /* 1 or 2 */
    int move_count;    /* 0 to 42 */
    char start_time[MAX_TIMESTAMP];
    char board[ROWS][COLS];
    PlayerProfile p1;
    PlayerProfile p2;
    HistoryStack undo_stack;
    HistoryStack redo_stack;
    int is_resumed;    /* 1 if loaded from game_<id>.txt */
} GameState;

typedef struct {
    int game_id;
    char timestamp[MAX_TIMESTAMP];  /* "YYYY-MM-DD HH:MM:SS" */
    char mode[8];                   /* "PvP" or "PvC" */
    char p1_name[MAX_NAME];
    int p1_score;
    char p2_name[MAX_NAME];
    int p2_score;
    char outcome[32];               /* "Player 1 Win", "Player 2 Win", "Draw" */
} MatchRecord;

#endif /* TYPES_H */