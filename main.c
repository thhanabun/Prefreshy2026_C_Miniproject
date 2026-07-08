#include <stdio.h>
#include <string.h>

#define MAX_TEAMS 100

typedef struct {
    char name[100];
    float points;
    int win;
    int lose;
    int draw;
    int goaldiff;
} team;

int findTeam(team teams[], int teamCount, char teamName[]) {
    for (int i = 0; i < teamCount; i++) {
        if (strcmp(teams[i].name, teamName) == 0) {
            return i;
        }
    }

    printf("%s team name not found\n", teamName);
    return -1;
}

int readTable(team teams[], char filename[]) {
    FILE *fp = fopen(filename, "r");
    int teamCount = 0;

    if (fp == NULL) {
        printf("Cannot open file\n");
        return 0;
    }

    while (teamCount < MAX_TEAMS &&
           fscanf(fp,
                  " %99[^,], %f, %d, %d, %d, %d",
                  teams[teamCount].name,
                  &teams[teamCount].points,
                  &teams[teamCount].win,
                  &teams[teamCount].lose,
                  &teams[teamCount].draw,
                  &teams[teamCount].goaldiff) == 6) {
        teamCount++;
    }

    fclose(fp);
    printf("Read data from %s successful.\n", filename);

    return teamCount;
}

void printTable(team teams[], int teamCount) {
    printf("+----------------------+----------+------+-------+-------+----------+\n");
    printf("| %-20s | %8s | %4s | %5s | %5s | %8s |\n",
           "Team name", "points", "wins", "loses", "draws", "GD");
    printf("+----------------------+----------+------+-------+-------+----------+\n");

    for (int i = 0; i < teamCount; i++) {
        printf("| %-20s | %8.2f | %4d | %5d | %5d | %8d |\n",
               teams[i].name,
               teams[i].points,
               teams[i].win,
               teams[i].lose,
               teams[i].draw,
               teams[i].goaldiff);
    }

    printf("+----------------------+----------+------+-------+-------+----------+\n");
}

float calculateUpdateScore(team teams[], int teamCount, char team1[], char team2[], int g1, int g2) {
    int idx1 = findTeam(teams, teamCount, team1);
    int idx2 = findTeam(teams, teamCount, team2);

    if (idx1 == -1 || idx2 == -1) {
        return 0;
    }

    float pointsDiff = teams[idx1].points - teams[idx2].points;

    if (pointsDiff < 0) {
        pointsDiff = -pointsDiff;
    }

    int goalDiff = g1 - g2;

    if (goalDiff < 0) {
        goalDiff = -goalDiff;
    }

    return 1.0 + (pointsDiff * 0.01) + (goalDiff * 0.5);
}

void updateTable(team teams[], int teamCount, char team1[], char team2[], int g1, int g2) {
    if (strcmp(team1, team2) == 0) {
        printf("Can't input same team\n");
        return;
    }

    if (g1 < 0 || g2 < 0) {
        printf("Goals can't be negative number\n");
        return;
    }

    int idx1 = findTeam(teams, teamCount, team1);
    int idx2 = findTeam(teams, teamCount, team2);

    if (idx1 == -1 || idx2 == -1) {
        printf("Some country name not include in data\n");
        return;
    }

    int matchGD = g1 - g2;
    float updateScore = calculateUpdateScore(teams, teamCount, team1, team2, g1, g2);

    if (matchGD > 0) {
        teams[idx1].win++;
        teams[idx1].goaldiff += matchGD;
        teams[idx1].points += updateScore;

        teams[idx2].lose++;
        teams[idx2].goaldiff -= matchGD;
        teams[idx2].points -= updateScore;
    } else if (matchGD < 0) {
        teams[idx1].lose++;
        teams[idx1].goaldiff += matchGD;
        teams[idx1].points -= updateScore;

        teams[idx2].win++;
        teams[idx2].goaldiff -= matchGD;
        teams[idx2].points += updateScore;
    } else {
        teams[idx1].draw++;
        teams[idx2].draw++;
    }

    printf("Update Table Complete\n");
}

int addNewTeam(team teams[], int teamCount, char newTeamName[], float newTeamPoint) {
    if (teamCount >= MAX_TEAMS) {
        printf("Team table is full\n");
        return teamCount;
    }

    strcpy(teams[teamCount].name, newTeamName);

    teams[teamCount].points = newTeamPoint;
    teams[teamCount].win = 0;
    teams[teamCount].lose = 0;
    teams[teamCount].draw = 0;
    teams[teamCount].goaldiff = 0;

    teamCount++;

    printf("add %s successful.\n", newTeamName);

    return teamCount;
}

int deleteTeam(team teams[], int teamCount, char deleteTeamName[]) {
    int idx = findTeam(teams, teamCount, deleteTeamName);

    if (idx == -1) {
        printf("Delete team failed\n");
        return teamCount;
    }

    for (int i = idx; i < teamCount - 1; i++) {
        teams[i] = teams[i + 1];
    }

    teamCount--;

    printf("delete %s successful.\n", deleteTeamName);

    return teamCount;
}

void sortTeams(team teams[], int teamCount) {
    team temp;

    for (int i = 0; i < teamCount - 1; i++) {
        for (int j = i + 1; j < teamCount; j++) {
            int shouldSwap = 0;

            if (teams[j].points > teams[i].points) {
                shouldSwap = 1;
            } else if (teams[j].points == teams[i].points &&
                       teams[j].goaldiff > teams[i].goaldiff) {
                shouldSwap = 1;
            } else if (teams[j].points == teams[i].points &&
                       teams[j].goaldiff == teams[i].goaldiff &&
                       strcmp(teams[j].name, teams[i].name) < 0) {
                shouldSwap = 1;
            }

            if (shouldSwap == 1) {
                temp = teams[i];
                teams[i] = teams[j];
                teams[j] = temp;
            }
        }
    }

    printf("Sort teams complete\n");
}

int main() {
    team teams[MAX_TEAMS];
    int teamCount = 0;
    int op;

    while (1) {
        printf("\nPlease Select a menu\n");
        printf("1. Read team ranking data.\n");
        printf("2. Print Ranking table.\n");
        printf("3. Result a Match\n");
        printf("4. Add new team\n");
        printf("5. Delete team\n");
        printf("6. Sort teams\n");
        printf("-1. Exit\n");

        printf("Enter menu option: ");
        scanf("%d", &op);

        if (op == -1) {
            break;
        } else if (op == 1) {
            printf("Reading team data from input.txt...\n");
            teamCount = readTable(teams, "input.txt");
        } else if (op == 2) {
            printTable(teams, teamCount);
        } else if (op == 3) {
            char team1[100];
            char team2[100];
            int g1;
            int g2;

            printf("Enter match result\n");
            printf("Format: team1 team2 goal1 goal2\n");
            printf("Example: Thailand Japan 2 1\n");
            printf("Input: ");
            scanf("%99s %99s %d %d", team1, team2, &g1, &g2);

            updateTable(teams, teamCount, team1, team2, g1, g2);
        } else if (op == 4) {
            char newTeamName[100];
            float newTeamPoint;

            printf("Enter new team data\n");
            printf("Format: teamName initialPoint\n");
            printf("Example: Korea 1500.50\n");
            printf("Input: ");
            scanf("%99s %f", newTeamName, &newTeamPoint);

            teamCount = addNewTeam(teams, teamCount, newTeamName, newTeamPoint);
        } else if (op == 5) {
            char deleteTeamName[100];

            printf("Enter team name to delete\n");
            printf("Example: Brazil\n");
            printf("Input: ");
            scanf("%99s", deleteTeamName);

            teamCount = deleteTeam(teams, teamCount, deleteTeamName);
        } else if (op == 6) {
            printf("Sorting teams by points, goal difference, and name...\n");
            sortTeams(teams, teamCount);
        } else {
            printf("Invalid menu option\n");
        }
    }

    printf("End of Program Goodbye\n");

    return 0;
}