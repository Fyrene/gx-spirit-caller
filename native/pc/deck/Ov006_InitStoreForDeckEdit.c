#include "game/ov006_core.h"

int Ov006_InitStoreForDeckEdit(CardStore *store) {
    int i;

    if (!pc_deck_load_tables())
        return 0;
    Fill32(0, store, sizeof(*store));
    Ov006_LoadGenres(store);
    Ov006_AllocRelatedCards(store);
    if (!Ov006_LoadRecipes(store)) {
        Ov006_FreeRelatedCards(store);
        Ov006_FreeGenres(store);
        return 0;
    }
    Ov006_LoadCardLimits(store);
    pc_get_player_deck(&store->deck);

    Ov006_SetSortOrder(store, LIST_TRUNK, SORT_NAME);
    Ov006_SetSortOrder(store, LIST_DECK, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_SIDE, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_FUSION, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_RELATED, SORT_FRAME);
    for (i = 0; i < LISTS; i++) {
        ClearFilters(store, i);
    }
    Ov006_RebuildLists(store);
    for (i = 0; i < LISTS; i++) {
        store->firstAmounts[i] = store->amounts[i];
    }
    return 1;
}
