#include <stdio.h>
#include "omi1.h"

int savePartnerCards(struct Game *g)
{
    FILE *file = fopen("partner_cards.txt", "w");
    int i;

    if (file == NULL) return 0;

    for (i = 0; i < g->handCount[2]; i++) {
        fprintf(file, "%d %c\n", g->hands[2][i].rank, g->hands[2][i].suit);
    }

    fclose(file);
    return 1;
}

int loadPartnerCards(struct Card hand[])
{
    FILE *file = fopen("partner_cards.txt", "r");
    int count = 0;
    int rank;
    char suit;

    if (file == NULL) return 0;

    while (count < 8 && fscanf(file, "%d %c", &rank, &suit) == 2) {
        if (rank >= 7 && rank <= 14 &&
            (suit == 'C' || suit == 'D' || suit == 'H' || suit == 'S')) {
            hand[count].rank = rank;
            hand[count].suit = suit;
            count++;
        }
    }

    fclose(file);
    return count;
}

int removeFromPartnerFile(struct Card card)
{
    struct Card cards[8];
    int count = loadPartnerCards(cards);
    int removed = 0;
    int i;
    FILE *file = fopen("partner_cards.txt", "w");

    if (file == NULL) return 0;

    for (i = 0; i < count; i++) {
        if (!removed && cards[i].rank == card.rank && cards[i].suit == card.suit) {
            removed = 1;
        } else {
            fprintf(file, "%d %c\n", cards[i].rank, cards[i].suit);
        }
    }

    fclose(file);
    return removed;
}

void writeResult(struct Game *g)
{
    FILE *file = fopen("match_result.txt", "w");

    if (file == NULL) {
        printf("Could not write match_result.txt.\n");
        return;
    }

    fprintf(file, "OMI MATCH RESULT\n");
    fprintf(file, "Deals played: %d\n", g->dealNumber);
    fprintf(file, "Team 1 score: %d\n", g->score[0]);
    fprintf(file, "Team 2 score: %d\n", g->score[1]);

    if (g->score[0] >= 10) fprintf(file, "Winner: Team 1\n");
    else fprintf(file, "Winner: Team 2\n");

    fclose(file);
}
