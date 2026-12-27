#include "game/ov006_core.h"

#include <string.h>

extern char gOv006_PathDeckSS9801[20], gOv006_PathDeckSS9802[20];

static int load_cards(Deck *deck, const char *path) {
    PcDuelDeck cards;
    if (!Deck_Load(&cards, path))
        return 0;
    _Static_assert(sizeof cards == sizeof *deck - offsetof(Deck, deckCount), "deck payload");
    memcpy((u8 *)deck + offsetof(Deck, deckCount), &cards, sizeof cards);
    return 1;
}
enum { TEXT_DECK_NAME = 1158 };

/* The first of the two decks is the deck, the second one is the trunk. */
int Ov006_InitStoreForDeckTune(CardStore *store) {
    int i;
    int j;

    if (!pc_deck_load_tables()) return 0;
    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    store->dropEmpty = 1;
    Ov006_LoadGenres(store);
    Ov006_LoadCardLimits(store);

    Fill32(0, &store->deck, sizeof(Deck));
    store->deck.language = gSave.language;
    const char *label = GameText_Get(TEXT_DECK_NAME);
    if (!label || strlen(label) >= sizeof store->deck.name) {
        Ov006_FreeGenres(store);
        return 0;
    }
    strcpy(store->deck.name, label);
    if (!load_cards(&store->deck, gOv006_PathDeckSS9801)) {
        Ov006_FreeGenres(store);
        return 0;
    }
    Ov006_AddDeckToTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    if (!load_cards(&store->deck, gOv006_PathDeckSS9802)) {
        Ov006_FreeGenres(store);
        return 0;
    }
    Ov006_AddDeckToTrunk(store);

    for (i = 0; i < LISTS; i++) {
        Ov006_SetSortOrder(store, i, SORT_FRAME);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    for (j = 0; j < LISTS; j++) {
        store->firstAmounts[j] = store->amounts[j];
    }
    return 1;
}
