#include "game/ov006_core.h"

/* For the recipes and for the card list; the lists stay empty. */
int Ov006_InitStoreForRecipes(CardStore *store) {
    int i;

    if (!pc_deck_load_tables()) return 0;
    Fill32(0, store, sizeof(*store));
    Ov006_LoadGenres(store);
    if (!Ov006_LoadRecipes(store)) {
        Ov006_FreeGenres(store);
        return 0;
    }
    Ov006_LoadCardLimits(store);

    Ov006_SetSortOrder(store, LIST_TRUNK, SORT_NAME);
    Ov006_SetSortOrder(store, LIST_DECK, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_SIDE, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_FUSION, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_RELATED, SORT_FRAME);
    for (i = 0; i < LISTS; i++) {
        ClearFilters(store, i);
    }
    for (i = 0; i < LISTS; i++) {
        store->firstAmounts[i] = store->amounts[i];
    }
    return 1;
}
