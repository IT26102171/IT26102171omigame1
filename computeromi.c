#include <stdlib.h>
#include "omi1.h"

static int valueOf(struct Game *g, struct Card card)
{
    if (card.suit == g->trump) return card.rank + 100;
    return card.rank;
}

static int weakestValid(struct Game *g, struct Card hand[], int valid[], int count)
{
    int best = valid[0];
    int i;

    for (i = 1; i < count; i++) {
        if (valueOf(g, hand[valid[i]]) < valueOf(g, hand[best])) {
            best = valid[i];
        }
    }

    return best;
}

static int strongestNonTrump(struct Game *g, struct Card hand[], int n)
{
    int best = -1;
    int i;

    for (i = 0; i < n; i++) {
        if (hand[i].suit != g->trump &&
            (best == -1 || hand[i].rank > hand[best].rank)) {
            best = i;
        }
    }

    return best;
}

static int selectFollowingCard(struct Game *g, struct Card hand[], int n,
                               int team, struct Card trick[], int who[], int count)
{
    int valid[8];
    int validCount = getValidMoves(hand, n, trick[0].suit, valid);
    int currentWinner = trickWinner(g, trick, count);
    int winningTeam = who[currentWinner] % 2;
    int best = -1;
    int i;

    /* If a teammate is already winning, keep a low card. */
    if (winningTeam == team) {
        return weakestValid(g, hand, valid, validCount);
    }

    /* Otherwise, try to beat the current winning card as cheaply as possible. */
    for (i = 0; i < validCount; i++) {
        int cardIndex = valid[i];

        if (beats(g, hand[cardIndex], trick[currentWinner])) {
            if (best == -1 ||
                valueOf(g, hand[cardIndex]) < valueOf(g, hand[best])) {
                best = cardIndex;
            }
        }
    }

    if (best == -1) {
        best = weakestValid(g, hand, valid, validCount);
    }

    return best;
}

struct Card partnerMove(struct Game *g, struct Card trick[], int who[], int count)
{
    struct Card partnerHand[8];
    struct Card selected;
    int number = loadPartnerCards(partnerHand);
    int index;

    if (number <= 0) {
        printf("Partner card file could not be read.\n");
        exit(1);
    }

    if (count == 0) {
        index = strongestNonTrump(g, partnerHand, number);
        if (index == -1) index = 0;
    } else {
        index = selectFollowingCard(g, partnerHand, number, 0, trick, who, count);
    }

    selected = partnerHand[index];

    if (!removeFromPartnerFile(selected)) {
        printf("Could not update partner_cards.txt.\n");
        exit(1);
    }

    return selected;
}

struct Card opponentMove(struct Game *g, int player, struct Card trick[],
                         int who[], int count)
{
    struct Card selected;
    struct Card *hand = g->hands[player];
    int n = g->handCount[player];
    int index;

    if (count > 0) {
        index = selectFollowingCard(g, hand, n, 1, trick, who, count);
    } else {
        int trumpCount = 0;
        int i;

        for (i = 0; i < n; i++) {
            if (hand[i].suit == g->trump) trumpCount++;
        }

        index = strongestNonTrump(g, hand, n);

        if (trumpCount >= 3) {
            index = -1;
            for (i = 0; i < n; i++) {
                if (hand[i].suit == g->trump &&
                    (index == -1 || hand[i].rank > hand[index].rank)) {
                    index = i;
                }
            }
        }

        if (index == -1) index = 0;
    }

    selected = hand[index];
    removeCard(hand, &g->handCount[player], index);
    return selected;
}
