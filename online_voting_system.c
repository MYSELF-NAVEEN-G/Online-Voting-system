#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_C 3
#define MAX_VOTERS 100

typedef struct Candidate {
    char name[50];
    int votes;
    char symbol;
} Candidate;

typedef struct Voter {
    char voterID[20];
    char password[20];
    bool voted;
} Voter;

// Function declarations
void displayAllCandidates();
void getVotes(int numVoters);
bool checkVoterCredentials(char voterID[], char password[]);
void displayWinner();

// Global arrays
Candidate allCandidates[MAX_C] = {
    {"John", 0, '!'},
    {"Alice", 0, '@'},
    {"Bob", 0, '#'}
};

Voter allVoters[MAX_VOTERS];
int voterCount = 3;  // Number of predefined voters
int votedCount = 0;

// Predefined voter credentials
char preDefinedVoterIDs[MAX_VOTERS][20] = {"V1001", "V1002", "V1003"};
char preDefinedPasswords[MAX_VOTERS][20] = {"232207", "232220", "232261"};

int main() {
    // Initialize voters
    for (int i = 0; i < voterCount; i++) {
        strcpy(allVoters[i].voterID, preDefinedVoterIDs[i]);
        strcpy(allVoters[i].password, preDefinedPasswords[i]);
        allVoters[i].voted = false;
    }

    printf("\n\t\t\t\t Online Voting System\n");
    printf("\t\t\t\t -------------------\n");

    int choice;
    do {
        printf("\nOptions:\n");
        printf("1. About OVS\n");
        printf("2. Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nAbout Online Voting System:\n");
                printf("Vote: Enter voter ID and password to cast your vote.\n");
                printf("Display Results: Shows the number of votes per candidate.\n");
                printf("Exit: Terminates the program.\n");
                break;

            case 2:
                getVotes(voterCount);
                break;

            case 3:
                displayWinner();
                break;

            case 4:
                printf("\nThanks for using our service.\n");
                return 0;

            default:
                printf("\nInvalid choice! Please enter a valid option.\n");
        }

        if (choice != 1 && choice != 4) {
            printf("\nDo you want to continue our service?\n");
            printf("1. Yes\n2. No\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 2) break;
        }

    } while (1);

    printf("\nThanks for using our service.\n");
    return 0;
}

void displayAllCandidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < MAX_C; i++) {
        printf("%d. %s (%c)\n", i + 1, allCandidates[i].name, allCandidates[i].symbol);
    }
    printf("\n");
}

void getVotes(int numVoters) {
    while (votedCount < numVoters) {
        displayAllCandidates();

        char voterID[20], password[20];
        printf("Enter your voter ID: ");
        scanf("%s", voterID);
        printf("Enter your password: ");
        scanf("%s", password);

        if (!checkVoterCredentials(voterID, password)) {
            printf("Invalid voter ID/password or voter has already voted!\n");
            continue;
        }

        int choice;
        printf("Enter your choice (1-%d): ", MAX_C);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_C) {
            allCandidates[choice - 1].votes++;
            votedCount++;

            for (int i = 0; i < voterCount; i++) {
                if (strcmp(allVoters[i].voterID, voterID) == 0) {
                    allVoters[i].voted = true;
                    break;
                }
            }

        } else {
            printf("Invalid choice! Please vote again.\n");
        }
    }
}

bool checkVoterCredentials(char voterID[], char password[]) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(allVoters[i].voterID, voterID) == 0 &&
            strcmp(allVoters[i].password, password) == 0 &&
            !allVoters[i].voted) {
            return true;
        }
    }
    return false;
}

void displayWinner() {
    int maxVotes = -1;
    int winnerIndex = -1;
    bool votesExist = false;

    for (int i = 0; i < MAX_C; i++) {
        if (allCandidates[i].votes > maxVotes) {
            maxVotes = allCandidates[i].votes;
            winnerIndex = i;
        }
        if (allCandidates[i].votes > 0) votesExist = true;
    }

    if (!votesExist) {
        printf("No votes cast yet.\n");
        return;
    }

    int countMaxVotes = 0;
    for (int i = 0; i < MAX_C; i++) {
        if (allCandidates[i].votes == maxVotes) countMaxVotes++;
    }

    if (countMaxVotes == MAX_C) {
        printf("No result is declared. All candidates have the same number of votes.\n");
    } else {
        printf("Winner: %s with %d votes.\n", allCandidates[winnerIndex].name, maxVotes);
    }
}
