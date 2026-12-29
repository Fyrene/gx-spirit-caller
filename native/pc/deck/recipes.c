#include "game/ov006_core.h"
#include "card.h"
#include "card_storage.h"
#include "duel_setup.h"
#include "save/game_save.h"
#include <stdlib.h>
#include <string.h>

extern DuelCardTables *gCardData;
extern void Recipe_DoNothing(void);
_Static_assert(sizeof(Deck) == 292 && offsetof(Deck, deckCount) == 28 &&
               offsetof(Save, namedDeck.language) + sizeof(Deck) <= sizeof(Save), "EUR saved deck");

/* Use the same two packed records as the Janken and battle scenes.
 * Only the label and language live outside the setup. */
_Static_assert(offsetof(Deck, fusion) == offsetof(Deck, deckCount) + offsetof(PcDuelDeck, extra) &&
               sizeof(Deck) - offsetof(Deck, deckCount) == sizeof(PcDuelDeck) &&
               offsetof(SharedState, random) + sizeof(PcDuelSetup) <= sizeof(SharedState),
               "EUR duel recipe storage");

static u8 *duel_cards(int index) {
    if ((unsigned)index >= 2) abort();
    return (u8 *)&gSharedState + offsetof(SharedState, random) +
           offsetof(PcDuelSetup, decks) + (size_t)index * sizeof(PcDuelDeck);
}

void Duel_GetDeck(int index, Deck *dst) {
    const u8 *cards = duel_cards(index);
    const char *name = gSharedState.deckNames[index];
    const char *end = memchr(name, 0, sizeof dst->name);
    if (!end) abort();
    dst->language = gSharedState.deckNameLanguages[index];
    memcpy(dst->name, name, (size_t)(end-name) + 1);
    memcpy((u8 *)dst + offsetof(Deck, deckCount), cards, sizeof(PcDuelDeck));
}

void Duel_SetDeck(int index, const Deck *src) {
    u8 *cards = duel_cards(index);
    const char *end = memchr(src->name, 0, sizeof src->name);
    if (!end) abort();
    gSharedState.deckNameLanguages[index] = src->language;
    memcpy(gSharedState.deckNames[index], src->name, (size_t)(end-src->name) + 1);
    memcpy(cards, (const u8 *)src + offsetof(Deck, deckCount), sizeof(PcDuelDeck));
}

void pc_get_player_deck(Deck *out) {
    memcpy(out, (const u8 *)&gSave + offsetof(Save, namedDeck.language), sizeof *out);
}

void pc_set_player_deck(const Deck *deck) {
    memcpy((u8 *)&gSave + offsetof(Save, namedDeck.language), deck, sizeof *deck);
}

void Card_LoadLinks(void) {
    char path[20];
    if (!card_main_data(0x020c6a74, path, sizeof path) || !memchr(path, 0, sizeof path))
        abort();
    if (!gCardData->extra)
        gCardData->extra = File_Load(path, 4, 0);
}

/* Recipe_GetDeckName and Recipe_GetDeckFile share a 33-entry index.
 * Keep the catalog lookup in its original one-based numbering. */
int Recipe_Load(int kind, int number, Deck *out) {
    Recipe_DoNothing();
    if (kind == RECIPE_OWN) {
        unsigned char bytes[sizeof(Deck)];
        if (pc_read_recipe(number, bytes) != 1)
            return 0;
        memcpy(out, bytes, sizeof bytes);
        return 1;
    }
    if (kind != RECIPE_SAMPLE || (unsigned)number >= SAMPLE_RECIPES)
        return 0;
    u16 indices[SAMPLE_RECIPES+1];
    if (!card_main_data(0x020b4a2c, indices, sizeof indices))
        return 0;
    PcDuelDeck cards;
    char name[26];
    if (!pc_load_catalog_deck(indices[number+1], &cards, name) || strlen(name) >= sizeof out->name)
        return 0;
    memset(out, 0, sizeof *out);
    out->language = gSave.language;
    memcpy(out->name, name, strlen(name)+1);
    memcpy((u8 *)out + offsetof(Deck, deckCount), &cards, sizeof cards);
    return 1;
}

extern void Recipe_SetAvailable(int, int, int);

int Recipe_Save(int kind, int number, const Deck *deck) {
    Recipe_DoNothing();
    switch (kind) {
    case RECIPE_OWN:
        if (!pc_write_recipe(number, (const u8 *)deck))
            return 0;
        break;
    case RECIPE_SAMPLE:
        if ((unsigned)number >= SAMPLE_RECIPES)
            return 0;
        break;
    default:
        return 0;
    }
    Recipe_SetAvailable(kind, number, 1);
    return 1;
}

int Recipe_Delete(int kind, int number) {
    Recipe_DoNothing();
    switch (kind) {
    case RECIPE_OWN:
        if (!pc_write_recipe(number, NULL))
            return 0;
        break;
    case RECIPE_SAMPLE:
        if ((unsigned)number >= SAMPLE_RECIPES)
            return 0;
        break;
    default:
        return 0;
    }
    Recipe_SetAvailable(kind, number, 0);
    return 1;
}

/* Ov006_SaveRecipe and Ov006_DeleteRecipe. Publish changes to the page
 * only after the backing device has accepted the original operation. */
int Ov006_SaveRecipe(CardStore *store, int number) {
    if ((unsigned)number >= OWN_RECIPES)
        return 0;
    Ov006_PackDeck(store);
    if (!Recipe_Save(RECIPE_OWN, number, &store->packed))
        return 0;
    Copy32(&store->packed, &store->ownRecipes[number], sizeof(Deck));
    store->ownPercents[number] = Deck_GetOwnedPercent(&store->packed);
    store->hasOwn[number / 32] |= 1u << (number % 32);
    return 1;
}

int Ov006_DeleteRecipe(CardStore *store, int number) {
    if ((unsigned)number >= OWN_RECIPES || !Recipe_Delete(RECIPE_OWN, number))
        return 0;
    Fill32(0, &store->ownRecipes[number], sizeof(Deck));
    store->ownPercents[number] = 0;
    store->hasOwn[number / 32] &= ~(1u << (number % 32));
    return 1;
}
