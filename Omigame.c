#include <stdio.h>
#include <stdlib.h>
#include "omi1.h"

int readNumber(int min, int max)
{
    int number;
    int result;
    int ch;

    while (1) {
        result = scanf("%d", &number);

        if (result == EOF) {
            printf("\nInput closed. Exiting game.\n");
            exit(0);
        }

        if (result != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Enter a number from %d to %d: ", min, max);
        } else if (number < min || number > max) {
            printf("Enter a number from %d to %d: ", min, max);
        } else {
            return number;
        }
    }
}

void showHand(struct Card hand[], int n)
{
    int i;

    printf("\nYour hand:\n");
    for (i = 0; i < n; i++) {
        printf("  %d) ", i + 1);
        writeCard(stdout, hand[i]);
        printf("\n");
    }
}

char chooseTrumpHuman(struct Game *g)
{
    int option;

    showHand(g->hands[0], g->handCount[0]);
    printf("\nChoose the trump suit:\n");
    printf("1. Clubs  2. Diamonds  3. Hearts  4. Spades\n");
    printf("Your choice: ");
    option = readNumber(1, 4);

    if (option == 1) return 'C';
    if (option == 2) return 'D';
    if (option == 3) return 'H';
    return 'S';
}

char chooseTrumpComputer(struct Game *g, int player)
{
    char suits[4] = {'C', 'D', 'H', 'S'};
    char selected = suits[0];
    int largestCount = -1;
    int s;
    int i;

    for (s = 0; s < 4; s++) {
        int count = 0;

        for (i = 0; i < g->handCount[player]; i++) {
            if (g->hands[player][i].suit == suits[s]) count++;
        }

        if (count > largestCount) {
            largestCount = count;
            selected = suits[s];
        }
    }

    return selected;
}

int getValidMoves(struct Card hand[], int n, char led, int valid[])
{
    int count = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (led == 0 || hand[i].suit == led) {
            valid[count] = i;
            count++;
        }
    }

    if (count == 0) {
        for (i = 0; i < n; i++) {
            valid[count] = i;
            count++;
        }
    }

    return count;
}

int humanMove(struct Game *g, char led)
{
    int valid[8];
    int count = getValidMoves(g->hands[0], g->handCount[0], led, valid);
    int choice;
    int i;

    while (1) {
        printf("Select a card number: ");
        choice = readNumber(1, g->handCount[0]) - 1;

        for (i = 0; i < count; i++) {
            if (valid[i] == choice) return choice;
        }

        printf("That card is not valid. You must follow the led suit if possible.\n");
    }
}

int beats(struct Game *g, struct Card a, struct Card b)
{
    if (a.suit == b.suit) {
        return a.rank > b.rank;
    }

    if (a.suit == g->trump && b.suit != g->trump) {
        return 1;
    }

    return 0;
}

int trickWinner(struct Game *g, struct Card trick[], int count)
{
    int best = 0;
    int i;

    for (i = 1; i < count; i++) {
        if (beats(g, trick[i], trick[best])) best = i;
    }

    return best;
}

void updateScores(struct Game *g)
{
    int winningTeam;
    int trumpTeam = g->trumpPlayer % 2;
    int points;

    printf("\nDeal %d finished.\n", g->dealNumber);
    printf("Tricks won: Team 1 = %d, Team 2 = %d\n",
           g->tricksWon[0], g->tricksWon[1]);

    fprintf(g->logFile, "Deal %d tricks: Team 1=%d Team 2=%d\n",
            g->dealNumber, g->tricksWon[0], g->tricksWon[1]);

    if (g->tricksWon[0] == g->tricksWon[1]) {
        g->specialDeal = 1;
        printf("The deal is a draw. The next deal will be a special deal.\n");
        fprintf(g->logFile, "Deal drawn. Next deal is special.\n");
        return;
    }

    winningTeam = g->tricksWon[0] > g->tricksWon[1] ? 0 : 1;

    if (g->specialDeal == 1) {
        points = 2;
        g->specialDeal = 0;
        printf("Special deal: the winning team receives 2 points.\n");
    } else if (winningTeam == trumpTeam) {
        points = 1;
    } else {
        points = 2;
    }

    g->score[winningTeam] += points;

    printf("Team %d wins the deal and receives %d point(s).\n",
           winningTeam + 1, points);
    printf("Current score: Team 1 = %d | Team 2 = %d\n",
           g->score[0], g->score[1]);

    fprintf(g->logFile, "Team %d receives %d point(s). Score %d-%d\n",
            winningTeam + 1, points, g->score[0], g->score[1]);
}

static int playOneTrick(struct Game *g, int leader, int trickNumber)
{
    struct Card playedCards[4];
    int playerOrder[4];
    int count = 0;
    int step;
    int player;
    int chosen;
    char ledSuit = 0;
    int winnerPosition;
    int winnerPlayer;

    printf("\n---------- TRICK %d ----------\n", trickNumber);
    printf("Trump: ");
    writeSuitName(stdout, g->trump);
    printf("\n");

    fprintf(g->logFile, "Trick %d started. Leader: ", trickNumber);
    writePlayer(g->logFile, leader);
    fprintf(g->logFile, "\n");

    for (step = 0; step < 4; step++) {
        player = (leader + step) % 4;

        if (player == 0) {
            printf("\nYour turn.\n");
            if (ledSuit != 0) {
                printf("Suit led: ");
                writeSuitName(stdout, ledSuit);
                printf("\n");
            }
            showHand(g->hands[0], g->handCount[0]);
            chosen = humanMove(g, ledSuit);
            playedCards[count] = g->hands[0][chosen];
            removeCard(g->hands[0], &g->handCount[0], chosen);
        } else if (player == 2) {
            playedCards[count] = partnerMove(g, playedCards, playerOrder, count);
            chosen = -1;
            (void)chosen;
            removeCard(g->hands[2], &g->handCount[2], 0);
            /* The partner file is the source used by partnerMove. Re-read it
               into the game hand so the in-memory count stays synchronized. */
            g->handCount[2] = loadPartnerCards(g->hands[2]);
        } else {
            playedCards[count] = opponentMove(g, player, playedCards, playerOrder, count);
        }

        playerOrder[count] = player;
        if (count == 0) ledSuit = playedCards[count].suit;

        printf("Played by ");
        writePlayer(stdout, player);
        printf(": ");
        writeCard(stdout, playedCards[count]);
        printf("\n");

        logCardPlay(g, player, playedCards[count]);
        count++;
    }

    winnerPosition = trickWinner(g, playedCards, 4);
    winnerPlayer = playerOrder[winnerPosition];
    g->tricksWon[winnerPlayer % 2]++;

    printf("Trick winner: ");
    writePlayer(stdout, winnerPlayer);
    printf("\n");

    fprintf(g->logFile, "Trick winner: ");
    writePlayer(g->logFile, winnerPlayer);
    fprintf(g->logFile, "\n");

    return winnerPlayer;
}

void playMatch(struct Game *g)
{
    int leader = 0;
    int i;
    struct Card deck[32];

    g->logFile = fopen("game_log.txt", "a");
    if (g->logFile == NULL) {
        printf("Could not open game_log.txt. Check folder permissions.\n");
        return;
    }

    fprintf(g->logFile, "\n========== NEW MATCH ==========\n");
    printf("\nA new match begins. You are Player 1.\n");

    while (g->score[0] < 10 && g->score[1] < 10) {
        g->dealNumber++;
        g->handCount[0] = 0;
        g->handCount[1] = 0;
        g->handCount[2] = 0;
        g->handCount[3] = 0;
        g->tricksWon[0] = 0;
        g->tricksWon[1] = 0;

        createDeck(deck);
        shuffleDeck(deck);

        printf("\n========== DEAL %d ==========\n", g->dealNumber);
        fprintf(g->logFile, "Deal %d begins.\n", g->dealNumber);

        dealCards(g, deck, 0, 4);

        g->trumpPlayer = (g->dealNumber - 1) % 4;
        printf("Four cards have been dealt to each player.\n");

        if (g->trumpPlayer == 0) {
            printf("You select the trump suit.\n");
            g->trump = chooseTrumpHuman(g);
        } else {
            g->trump = chooseTrumpComputer(g, g->trumpPlayer);
            printf("The trump selector is ");
            writePlayer(stdout, g->trumpPlayer);
            printf(". They selected ");
            writeSuitName(stdout, g->trump);
            printf(".\n");
        }

        fprintf(g->logFile, "Trump selected by ");
        writePlayer(g->logFile, g->trumpPlayer);
        fprintf(g->logFile, ": ");
        writeSuitName(g->logFile, g->trump);
        fprintf(g->logFile, "\n");

        dealCards(g, deck, 16, 4);

        for (i = 0; i < 4; i++) sortHand(g->hands[i], g->handCount[i]);

        if (!savePartnerCards(g)) {
            printf("Could not save partner_cards.txt. Match stopped.\n");
            break;
        }

        if (g->dealNumber == 1) leader = 0;
        else leader = g->trumpPlayer;

        for (i = 1; i <= 8; i++) {
            leader = playOneTrick(g, leader, i);
        }

        updateScores(g);
        fprintf(g->logFile, "Score after deal %d: Team 1=%d Team 2=%d\n",
                g->dealNumber, g->score[0], g->score[1]);
    }

    printf("\n========== MATCH FINISHED ==========\n");
    if (g->score[0] >= 10) printf("Congratulations! Team 1 wins the match.\n");
    else printf("Team 2 wins the match. Better luck next time!\n");

    fprintf(g->logFile, "Final result: Team 1=%d Team 2=%d. Winner: Team %d\n",
            g->score[0], g->score[1], g->score[0] >= 10 ? 1 : 2);
    fclose(g->logFile);
    g->logFile = NULL;

    writeResult(g);
}


void logCardPlay(struct Game *g, int player, struct Card card)
{
    fprintf(g->logFile, "Card played by ");
    writePlayer(g->logFile, player);
    fprintf(g->logFile, ": ");
    writeCard(g->logFile, card);
    fprintf(g->logFile, "\n");
}
