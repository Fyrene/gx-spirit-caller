#pragma once
#include <stdint.h>
#include <stddef.h>

/* EUR Duel_RunScene copies two adjacent records, 264 bytes each.
 * The original deck reader counts side slots in its 95-word prefix.
 * One final halfword pads the extra deck to the next record. */
typedef struct {
    uint32_t deckCount, sideCount, extraCount;
    uint16_t deck[80], side[15], extra[30], padding;
} PcDuelDeck;
typedef struct {
    int seed, local, controllers[2], first;
    PcDuelDeck decks[2];
    int trailing[2];
} PcDuelSetup;
_Static_assert(sizeof(PcDuelDeck) == 264 && offsetof(PcDuelDeck,extra) == 202 &&
               sizeof(PcDuelSetup) == 556 && offsetof(PcDuelSetup,decks[1]) == 284,
               "EUR setup copy and deck boundaries");
extern PcDuelSetup data_ov002_022cd73c;
void func_ov002_021ba834(int player, const PcDuelDeck *in);
int func_ov002_021ae89c(void);
int func_ov002_021aea58(void);
