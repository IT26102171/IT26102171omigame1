#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "omi1.h"

void showRules(void)
{
    printf("\n================ OMI RULES ================\n");
    printf("Four players use a 32-card deck: 7, 8, 9, 10, J, Q, K, A.\n");
    printf("Player 1 and Player 3 form Team 1.\n");
    printf("Player 2 and Player 4 form Team 2.\n");
    printf("Each player receives eight cards in a deal.\n");
    printf("Trump is selected after the first four cards are dealt.\n");
    printf("Follow the suit led whenever you have that suit.\n");
    printf("The highest card of the led suit wins unless a trump is played.\n");
    printf("The trick winner leads the next trick. A deal has eight tricks.\n");
    printf("Normal scoring: trump selector's team gets 1 if it wins;\n");
    printf("otherwise the opposing team gets 2. A draw makes the next deal\n");
    printf("special; its winner receives 2 points.\n");
    printf("The first team to reach 10 points wins the match.\n");
    printf("===========================================\n");
}

int main(void)
{
    struct Game game = {0};
    int choice;

    srand((unsigned int)time(NULL));

    printf("=================================\n");
    printf("          OMI CARD GAME\n");
    printf("=================================\n");

    do {
        printf("\n1. Start a new match\n");
        printf("2. Read the rules\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        choice = readNumber(1, 3);

        if (choice == 1) {
            game.score[0] = 0;
            game.score[1] = 0;
            game.specialDeal = 0;
            game.dealNumber = 0;
            playMatch(&game);
        } else if (choice == 2) {
            showRules();
        } else {
            printf("Thanks for playing Omi!\n");
        }
    } while (choice != 3);

    return 0;
}
