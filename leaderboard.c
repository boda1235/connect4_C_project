#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "leaderboard.h"
#include "utils.h"

int load_all_players(PlayerProfile players[], int max_players) {
    if (players == NULL || max_players <= 0) { return 0; }
    FILE *f = fopen("players.txt", "r");
    if (f == NULL) { return 0; }
    char line[512];
    int count = 0;
    while (count < max_players && fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "%99[^|]|%d|%d|%d|%d|%d|%d",
                   players[count].full_name,
                   &players[count].age,
                   &players[count].matches_played,
                   &players[count].wins,
                   &players[count].losses,
                   &players[count].draws,
                   &players[count].highest_score) == 7) {
            count++;
        }
    }
    fclose(f);
    return count;
}

int load_all_matches(MatchRecord matches[], int max_matches) {
    if (matches == NULL || max_matches <= 0) { return 0; }
    FILE *f = fopen("match_history.txt", "r");
    if (f == NULL) { return 0; }
    char line[512];
    int count = 0;
    while (count < max_matches && fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "%d|%31[^|]|%7[^|]|%99[^|]|%d|%99[^|]|%d|%31[^\r\n]",
                   &matches[count].game_id,
                   matches[count].timestamp,
                   matches[count].mode,
                   matches[count].p1_name,
                   &matches[count].p1_score,
                   matches[count].p2_name,
                   &matches[count].p2_score,
                   matches[count].outcome) == 8) {
            count++;
        }
    }
    fclose(f);
    return count;
}

void sort_players_leaderboard(PlayerProfile players[], int count) {
    if (players == NULL || count <= 1) { return; }
    int swapped;
    for (int i = 0; i < count - 1; i++) {
        swapped = 0;
        for (int j = 0; j < count - i - 1; j++) {
            if (players[j].wins < players[j + 1].wins) {
                PlayerProfile temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
                swapped = 1;
            } else if (players[j].wins == players[j + 1].wins &&
                       players[j].highest_score < players[j + 1].highest_score) {
                PlayerProfile temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void print_top_players_leaderboard(void) {
    PlayerProfile players[MAX_PLAYERS];

    int count = load_all_players(players, MAX_PLAYERS);
    if (count == 0) {
        printf("%sno players were found%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }
    sort_players_leaderboard(players, count);
    printf("Rank " COLOR_GREEN "|" COLOR_RESET " Player Name " COLOR_GREEN "|" COLOR_RESET
           " Highest Score " COLOR_GREEN "|" COLOR_RESET " W - L - D " COLOR_GREEN "|" COLOR_RESET
           " Matches Played\n");
    for (int i = 0; i < count; i++) {
        printf("%d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
               " %d " COLOR_GREEN "|" COLOR_RESET " %d - %d - %d " COLOR_GREEN "|" COLOR_RESET
               " %d\n",
               i + 1,
               players[i].full_name,
               players[i].highest_score,
               players[i].wins,
               players[i].losses,
               players[i].draws,
               players[i].matches_played);
    }
}

int case_sensitive(const char *a, const char *b) {
    if (a == NULL || b == NULL) { return 0; }
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char) a[i]) != tolower((unsigned char) b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

void print_player_search(const char *target_name) {
    if (target_name == NULL || target_name[0] == '\0') {
        printf("%sinvalid player name%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    PlayerProfile players[MAX_PLAYERS];
    int count = load_all_players(players, MAX_PLAYERS);
    if (count == 0) {
        printf("%sno players were found%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (case_sensitive(players[i].full_name, target_name) == 1) {
            printf("Name: %s " COLOR_GREEN "|" COLOR_RESET " Age: %d " COLOR_GREEN "|" COLOR_RESET
                   " Highest Score: %d " COLOR_GREEN "|" COLOR_RESET
                   " W - L - D: %d - %d - %d " COLOR_GREEN "|" COLOR_RESET
                   " Matches Played: %d\n",
                   players[i].full_name,
                   players[i].age,
                   players[i].highest_score,
                   players[i].wins,
                   players[i].losses,
                   players[i].draws,
                   players[i].matches_played);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("%splayer not found%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    MatchRecord matches[MAX_MATCHES];
    int m_count = load_all_matches(matches, MAX_MATCHES);

    int matches_found = 0;
    for (int i = 0; i < m_count; i++) {
        if (case_sensitive(matches[i].p1_name, target_name) == 1 ||
            case_sensitive(matches[i].p2_name, target_name) == 1) {
            if (matches_found == 0) {
                printf("Game ID " COLOR_GREEN "|" COLOR_RESET " Timestamp " COLOR_GREEN "|" COLOR_RESET
                       " Mode " COLOR_GREEN "|" COLOR_RESET " Player 1 " COLOR_GREEN "|" COLOR_RESET
                       " Score " COLOR_GREEN "|" COLOR_RESET " Player 2 " COLOR_GREEN "|" COLOR_RESET
                       " Score " COLOR_GREEN "|" COLOR_RESET " Outcome\n");
            }
            printf("%d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %s " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s\n",
                   matches[i].game_id,
                   matches[i].timestamp,
                   matches[i].mode,
                   matches[i].p1_name,
                   matches[i].p1_score,
                   matches[i].p2_name,
                   matches[i].p2_score,
                   matches[i].outcome);
            matches_found++;
        }
    }

    if (matches_found == 0) {
        printf("%sno matches were found%s\n", COLOR_YELLOW, COLOR_RESET);
    }
}

void print_highest_score_record(void) {
    MatchRecord matches[MAX_MATCHES];
    int count = load_all_matches(matches, MAX_MATCHES);
    if (count == 0) {
        printf("%sno matches were found%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }

    int max_score = matches[0].p1_score;
    for (int i = 0; i < count; i++) {
        if (matches[i].p1_score > max_score) {
            max_score = matches[i].p1_score;
        }
        if (matches[i].p2_score > max_score) {
            max_score = matches[i].p2_score;
        }
    }

    printf("%sHighest Single-Match Score: %s%d%s\n", COLOR_YELLOW, COLOR_BLUE, max_score, COLOR_RESET);
    printf("Player " COLOR_GREEN "|" COLOR_RESET " Score " COLOR_GREEN "|" COLOR_RESET
           " Game ID " COLOR_GREEN "|" COLOR_RESET " Opponent " COLOR_GREEN "|" COLOR_RESET
           " Timestamp\n");
    for (int i = 0; i < count; i++) {
        if (matches[i].p1_score == max_score) {
            printf("%s " COLOR_GREEN "|" COLOR_RESET " %d " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %s\n",
                   matches[i].p1_name,
                   matches[i].p1_score,
                   matches[i].game_id,
                   matches[i].p2_name,
                   matches[i].timestamp);
        }
        if (matches[i].p2_score == max_score) {
            printf("%s " COLOR_GREEN "|" COLOR_RESET " %d " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %s\n",
                   matches[i].p2_name,
                   matches[i].p2_score,
                   matches[i].game_id,
                   matches[i].p1_name,
                   matches[i].timestamp);
        }
    }
}

void sort_matches_by_date(MatchRecord matches[], int count) {
    if (matches == NULL || count <= 1) { return; }
    for (int i = 0; i < count - 1; i++) {
        int best_idx = i;

        for (int j = i + 1; j < count; j++) {
            int cmp = strcmp(matches[j].timestamp, matches[best_idx].timestamp);

            if (cmp > 0 || (cmp == 0 && matches[j].game_id > matches[best_idx].game_id)) {
                best_idx = j;
            }
        }

        if (best_idx != i) {
            MatchRecord temp = matches[i];
            matches[i] = matches[best_idx];
            matches[best_idx] = temp;
        }
    }
}

void print_recent_matches(const char *date_filter) {
    MatchRecord matches[MAX_MATCHES];
    int count = load_all_matches(matches, MAX_MATCHES);
    if (count == 0) {
        printf("%sno matches were found%s\n", COLOR_YELLOW, COLOR_RESET);
        return;
    }
    sort_matches_by_date(matches, count);

    int found = 0;
    if (date_filter == NULL || date_filter[0] == '\0') {
        printf("Game ID " COLOR_GREEN "|" COLOR_RESET " Timestamp " COLOR_GREEN "|" COLOR_RESET
               " Mode " COLOR_GREEN "|" COLOR_RESET " Player 1 " COLOR_GREEN "|" COLOR_RESET
               " Score " COLOR_GREEN "|" COLOR_RESET " Player 2 " COLOR_GREEN "|" COLOR_RESET
               " Score " COLOR_GREEN "|" COLOR_RESET " Outcome\n");
        for (int i = 0; i < count && i < 5; i++) {
            printf("%d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %s " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                   " %d " COLOR_GREEN "|" COLOR_RESET " %s\n",
                   matches[i].game_id,
                   matches[i].timestamp,
                   matches[i].mode,
                   matches[i].p1_name,
                   matches[i].p1_score,
                   matches[i].p2_name,
                   matches[i].p2_score,
                   matches[i].outcome);
            found++;
        }
    } else {
        int day, month, year;
        char extra;
        if (sscanf(date_filter, "%d/%d/%d%c", &day, &month, &year, &extra) != 3 ||
            day < 1 || day > 31 || month < 1 || month > 12 || year < 1000 || year > 9999) {
            printf("%sinvalid date format (use DD/MM/YYYY)%s\n", COLOR_YELLOW, COLOR_RESET);
            return;
        }
        char target_date[16];
        snprintf(target_date, sizeof(target_date), "%04d-%02d-%02d", year, month, day);

        for (int i = 0; i < count; i++) {
            if (strncmp(matches[i].timestamp, target_date, 10) == 0) {
                if (found == 0) {
                    printf("Game ID " COLOR_GREEN "|" COLOR_RESET " Timestamp " COLOR_GREEN "|" COLOR_RESET
                           " Mode " COLOR_GREEN "|" COLOR_RESET " Player 1 " COLOR_GREEN "|" COLOR_RESET
                           " Score " COLOR_GREEN "|" COLOR_RESET " Player 2 " COLOR_GREEN "|" COLOR_RESET
                           " Score " COLOR_GREEN "|" COLOR_RESET " Outcome\n");
                }
                printf("%d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                       " %s " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                       " %d " COLOR_GREEN "|" COLOR_RESET " %s " COLOR_GREEN "|" COLOR_RESET
                       " %d " COLOR_GREEN "|" COLOR_RESET " %s\n",
                       matches[i].game_id,
                       matches[i].timestamp,
                       matches[i].mode,
                       matches[i].p1_name,
                       matches[i].p1_score,
                       matches[i].p2_name,
                       matches[i].p2_score,
                       matches[i].outcome);
                found++;
            }
        }
    }

    if (found == 0) {
        printf("%sno matches were found%s\n", COLOR_YELLOW, COLOR_RESET);
    }
}

void run_leaderboard_menu(void) {
    int choice;

    do {
        printf("\n%s=== Leaderboard & Match History ===%s\n", COLOR_YELLOW, COLOR_RESET);
        printf("%s[1]%s. Top Players Leaderboard\n", COLOR_BLUE, COLOR_RESET);
        printf("%s[2]%s. Search Player Profile & History\n", COLOR_BLUE, COLOR_RESET);
        printf("%s[3]%s. Highest Single-Match Score Record\n", COLOR_BLUE, COLOR_RESET);
        printf("%s[4]%s. Recent Matches (Last 5 or Filter by Date)\n", COLOR_BLUE, COLOR_RESET);
        printf("%s[5]%s. Back to Main Menu\n", COLOR_BLUE, COLOR_RESET);

        char prompt[128];
        snprintf(prompt, sizeof(prompt), "%sEnter your choice (1-5): %s", COLOR_YELLOW, COLOR_RESET);
        choice = read_int_in_range(prompt, 1, 5);

        switch (choice) {
            case 1:
                print_top_players_leaderboard();
                break;

            case 2: {
                char target_name[100];
                printf("%sEnter player name: %s", COLOR_YELLOW, COLOR_RESET);
                if (fgets(target_name, sizeof(target_name), stdin) != NULL) {
                    target_name[strcspn(target_name, "\r\n")] = '\0';
                    print_player_search(target_name);
                }
                break;
            }

            case 3:
                print_highest_score_record();
                break;

            case 4: {
                char date_filter[32];
                printf("%sEnter date (DD/MM/YYYY) or press Enter for last 5: %s", COLOR_YELLOW, COLOR_RESET);
                if (fgets(date_filter, sizeof(date_filter), stdin) != NULL) {
                    date_filter[strcspn(date_filter, "\r\n")] = '\0';
                    print_recent_matches(date_filter);
                }
                break;
            }

            case 5:
                printf("%sReturning to Main Menu...%s\n", COLOR_YELLOW, COLOR_RESET);
                break;
        }
    } while (choice != 5);
}