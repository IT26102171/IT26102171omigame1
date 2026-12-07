#include <stdio.h>
#include <stdlib.h>
#include "omi1.h"

void createDeck(struct Card deck[])
{
    char suitList[4] = {'C', 'D', 'H', 'S'};
    int position = 0;
    int s;
    int value;

    for (s = 0; s < 4; s++) {
        for (value = 7; value <= 14; value++) {
            deck[position].suit = suitList[s];
            deck[position].rank = value;
            position++;
        }
    }
}

void shuffleDeck(struct Card deck[])
{
    int i;

    for (i = 31; i > 0; i--) {
        int randomPlace = rand() % (i + 1);
        struct Card saved = deck[i];
        deck[i] = deck[randomPlace];
        deck[randomPlace] = saved;
    }
}

void dealCards(struct Game *g, struct Card deck[], int start, int amount)
{
    int position = start;
    int round;
    int player;

    for (round = 0; round < amount; round++) {
        for (player = 0; player < 4; player++) {
            if (g->handCount[player] < 8) {
                g->hands[player][g->handCount[player]] = deck[position];
                g->handCount[player]++;
                position++;
            }
        }
    }
}

void writeCard(FILE *f, struct Card c)
{
    if (c.rank >= 7 && c.rank <= 10) {
        fprintf(f, "%d", c.rank);
    } else if (c.rank >= 11 && c.rank <= 14) {
        fprintf(f, "%c", "JQKA"[c.rank - 11]);
    } else {
        fprintf(f, "?");
    }
    fprintf(f, "%c", c.suit);
}

void writeSuitName(FILE *f, char suit)
{
    if (suit == 'C') fprintf(f, "Clubs");
    else if (suit == 'D') fprintf(f, "Diamonds");
    else if (suit == 'H') fprintf(f, "Hearts");
    else if (suit == 'S') fprintf(f, "Spades");
    else fprintf(f, "Unknown");
}

void writePlayer(FILE *f, int player)
{
    if (player == 0) fprintf(f, "Player 1 (You)");
    else if (player == 1) fprintf(f, "Player 2 (Computer)");
    else if (player == 2) fprintf(f, "Player 3 (Partner)");
    else fprintf(f, "Player 4 (Computer)");
}

void sortHand(struct Card hand[], int n)
{
    int i;
    int j;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (hand[j].suit > hand[j + 1].suit ||
                (hand[j].suit == hand[j + 1].suit &&
                 hand[j].rank > hand[j + 1].rank)) {
                struct Card temp = hand[j];
                hand[j] = hand[j + 1];
                hand[j + 1] = temp;
            }
        }
    }
}

void removeCard(struct Card hand[], int *n, int index)
{
    int i;

    if (index < 0 || index >= *n) return;

    for (i = index; i < *n - 1; i++) {
        hand[i] = hand[i + 1];
    }
    (*n)--;
}
