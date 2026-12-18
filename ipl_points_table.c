/* IPL Points Table using Arrays and Sorting — ADS PBL */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define TEAMS 10
#define NAME_LEN 30

/* Each index identifies the same team in every parallel array. */
static const char names[TEAMS][NAME_LEN] = {
    "Chennai Super Kings", "Mumbai Indians",
    "Royal Challengers Bengaluru", "Kolkata Knight Riders",
    "Delhi Capitals", "Sunrisers Hyderabad",
    "Rajasthan Royals", "Punjab Kings",
    "Gujarat Titans", "Lucknow Super Giants"
};
static int played[TEAMS], won[TEAMS], lost[TEAMS], tied[TEAMS], points[TEAMS];
static long long runsFor[TEAMS], runsAgainst[TEAMS];
static long long ballsFaced[TEAMS], ballsBowled[TEAMS];
static double nrr[TEAMS];
static int rankOrder[TEAMS];

/* Return 0 at EOF, -1 for an overlong line, or 1 on success. */
static int readLine(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) return 0;
    size_t len = strlen(buf);
    if (len && buf[len-1] == '\n') buf[len-1] = '\0';
    else if (!feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        return -1;
    }
    return 1;
}

static int readInt(const char *prompt, int min, int max, int *value) {
    char buf[128], *end;
    printf("%s", prompt);
    int status = readLine(buf, sizeof buf);
    if (status != 1) return status;
    errno = 0;
    long n = strtol(buf, &end, 10);
    if (end == buf || errno == ERANGE) return -1;
    while (isspace((unsigned char)*end)) end++;
    if (*end || n < min || n > max) return -1;
    *value = (int)n;
    return 1;
}

/* Cricket overs use a ball digit, not a decimal fraction: 19.4 = 118 balls. */
static int oversToBalls(const char *overs) {
    const char *p = overs;
    int whole = 0, part = 0;
    if (!isdigit((unsigned char)*p)) return -1;
    while (isdigit((unsigned char)*p)) {
        whole = whole * 10 + (*p++ - '0');
        if (whole > 20) return -1;
    }
    if (*p == '.') {
        p++;
        if (*p < '0' || *p > '5') return -1;
        part = *p++ - '0';
    }
    if (*p || whole * 6 + part > 120 || whole * 6 + part < 1) return -1;
    return whole * 6 + part;
}

static int readScore(int team, int *runs, int *balls) {
    char buf[128], overs[64], extra[2];
    printf("%s - runs and overs faced: ", names[team]);
    int status = readLine(buf, sizeof buf);
    if (status != 1) return status;
    char runText[64], *end;
    if (sscanf(buf, "%63s %63s %1s", runText, overs, extra) != 2) return -1;
    errno = 0;
    long score = strtol(runText, &end, 10);
    if (end == runText || *end || errno == ERANGE || score < 0 || score > INT_MAX) return -1;
    *balls = oversToBalls(overs);
    if (*balls < 1) return -1;
    *runs = (int)score;
    return 1;
}

static void calculateNRR(int i) {
    if (ballsFaced[i] > 0 && ballsBowled[i] > 0)
        nrr[i] = runsFor[i] / (ballsFaced[i] / 6.0)
               - runsAgainst[i] / (ballsBowled[i] / 6.0);
}

static void resetRank(void) {
    for (int i = 0; i < TEAMS; i++) rankOrder[i] = i;
}

static int ranksAbove(int a, int b) {
    if (points[a] != points[b]) return points[a] > points[b];
    return nrr[a] > nrr[b];
}

/* Stable bubble sort: points descending, then NRR descending. */
static void bubbleSortByPoints(void) {
    resetRank();
    for (int i = 0; i < TEAMS - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < TEAMS - 1 - i; j++) {
            if (ranksAbove(rankOrder[j+1], rankOrder[j])) {
                int temp = rankOrder[j];
                rankOrder[j] = rankOrder[j+1];
                rankOrder[j+1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

/* Selection sort: wins descending, then points descending. */
static void selectionSortByWins(void) {
    resetRank();
    for (int i = 0; i < TEAMS - 1; i++) {
        int max = i;
        for (int j = i + 1; j < TEAMS; j++) {
            int a = rankOrder[j], b = rankOrder[max];
            if (won[a] > won[b] || (won[a] == won[b] && points[a] > points[b])) max = j;
        }
        if (max != i) {
            int temp = rankOrder[i];
            rankOrder[i] = rankOrder[max];
            rankOrder[max] = temp;
        }
    }
}

static void displayTable(const char *heading) {
    printf("\n--- %s ---\n", heading);
    printf("%-4s %-28s %3s %3s %3s %3s %4s %8s\n", "Pos", "Team", "P", "W", "L", "T", "Pts", "NRR");
    for (int i = 0; i < TEAMS; i++) {
        int t = rankOrder[i];
        printf("%-4d %-28s %3d %3d %3d %3d %4d %+8.3f\n",
               i+1, names[t], played[t], won[t], lost[t], tied[t], points[t], nrr[t]);
    }
}

static void listTeams(void) {
    printf("\n--- TEAM LIST ---\n");
    for (int i = 0; i < TEAMS; i++) printf("%2d. %s\n", i+1, names[i]);
}

static void addMatchResult(void) {
    int a, b, runsA, runsB, ballsA, ballsB;
    listTeams();
    if (readInt("Enter team A number (1-10): ", 1, TEAMS, &a) != 1 ||
        readInt("Enter team B number (1-10): ", 1, TEAMS, &b) != 1 || a == b) {
        puts("Invalid team selection."); return;
    }
    a--; b--;
    if (readScore(a, &runsA, &ballsA) != 1 || readScore(b, &runsB, &ballsB) != 1) {
        puts("Invalid score. Use non-negative runs and overs from 0.1 through 20.0.");
        return;
    }
    played[a]++; played[b]++;
    runsFor[a] += runsA; runsAgainst[a] += runsB;
    runsFor[b] += runsB; runsAgainst[b] += runsA;
    ballsFaced[a] += ballsA; ballsBowled[a] += ballsB;
    ballsFaced[b] += ballsB; ballsBowled[b] += ballsA;
    if (runsA > runsB) {
        won[a]++; lost[b]++; points[a] += 2;
        printf("Result: %s won the match.\n", names[a]);
    } else if (runsB > runsA) {
        won[b]++; lost[a]++; points[b] += 2;
        printf("Result: %s won the match.\n", names[b]);
    } else {
        tied[a]++; tied[b]++; points[a]++; points[b]++;
        puts("Result: Match tied. One point each.");
    }
    calculateNRR(a); calculateNRR(b);
}

/* Case-insensitive substring match used in the linear search. */
static int contains(const char *name, const char *key) {
    size_t n = strlen(key);
    for (; *name; name++) {
        size_t i = 0;
        while (i < n && name[i] && tolower((unsigned char)name[i]) == tolower((unsigned char)key[i])) i++;
        if (i == n) return 1;
    }
    return 0;
}

static void searchTeam(void) {
    char key[128];
    printf("Enter part of the team name: ");
    if (readLine(key, sizeof key) != 1 || !*key) { puts("Invalid search."); return; }
    bubbleSortByPoints();
    int found = 0;
    for (int i = 0; i < TEAMS; i++) {
        if (contains(names[i], key)) {
            int rank = 0;
            while (rank < TEAMS && rankOrder[rank] != i) rank++;
            printf("Found: %s | Position: %d | Played: %d | Won: %d | Points: %d | NRR: %+.3f\n",
                   names[i], rank+1, played[i], won[i], points[i], nrr[i]);
            found = 1;
        }
    }
    if (!found) puts("Team not found.");
}

static void showTopFour(void) {
    bubbleSortByPoints();
    puts("\n--- CURRENT TOP 4 TEAMS ---");
    for (int i = 0; i < 4; i++) {
        int t = rankOrder[i];
        printf("%d. %s (%d pts, NRR %+.3f)\n", i+1, names[t], points[t], nrr[t]);
    }
}

int main(void) {
    for (;;) {
        int choice;
        puts("\n====== IPL POINTS TABLE ======");
        puts("1. Enter Match Result\n2. Display Points Table (Sorted by Points and NRR)\n3. Display Teams Sorted by Wins\n4. Search Team\n5. Show Top 4 Teams\n6. Exit");
        int status = readInt("Enter your choice: ", 1, 6, &choice);
        if (status == 0) break;
        if (status != 1) { puts("Invalid choice. Select from 1 to 6."); continue; }
        switch (choice) {
            case 1: addMatchResult(); break;
            case 2: bubbleSortByPoints(); displayTable("IPL POINTS TABLE"); break;
            case 3: selectionSortByWins(); displayTable("TEAMS SORTED BY WINS"); break;
            case 4: searchTeam(); break;
            case 5: showTopFour(); break;
            case 6: puts("Thank you!"); return 0;
        }
    }
    return 0;
}
