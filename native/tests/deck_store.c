#include "deck/game/ov006_core.h"
#include "card.h"
#include "card_storage.h"
#include "save/game_save.h"
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"deck:%d %s\n", __LINE__, #x); return 1; } } while (0)
_Static_assert(sizeof(Deck) == 292 && offsetof(Deck, deck) == 40 &&
               sizeof(CardEntry) == 4, "EUR deck and list entries");
static CardStore store;
static int counts[8192];

int main(int argc, char **argv) {
    CHECK(argc == 4 && card_open_eur(argv[1]));
    CHECK(pc_backup_open_readonly(argv[2]) && Save_CheckBackup() && Save_Read() && pc_backup_close());
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    CardData_Load(gSave.language);
    CHECK(pc_deck_load_tables() && Ov006_LoadGenres(&store) && gOv006_Order.genres);
    CHECK(Ov006_LoadCardLimits(&store));
    memcpy(&store.deck, (u8 *)&gSave + offsetof(Save, deckNameLanguage), sizeof(Deck));
    CHECK(store.deck.deckCount >= MIN_DECK && store.deck.deckCount <= MAX_DECK);
    CHECK(store.deck.sideCount == 0 && store.deck.fusionCount == 0);
    CHECK(Ov006_FillTrunk(&store));
    int total = store.amounts[LIST_TRUNK];
    CHECK(Ov006_TakeDeckFromTrunk(&store));
    CHECK(store.amounts[LIST_DECK] == store.deck.deckCount);
    CHECK(store.amounts[LIST_TRUNK] + store.amounts[LIST_DECK] == total);
    for (int i = 0; i < store.deck.deckCount; i++)
        counts[store.deck.deck[i]]++;
    for (int i = 0; i < store.counts[LIST_TRUNK]; i++) {
        CardEntry e = store.trunk[i];
        CHECK(e.amount + counts[e.id] == Card_GetOwnedCount(e.id));
    }
    int id = store.deckCards[0].id;
    int amount = store.deckCards[0].amount;
    CHECK(!Ov006_MoveCards(&store, LIST_SIDE, LIST_DECK, id, amount + 1));
    CHECK(Ov006_MoveCards(&store, LIST_SIDE, LIST_DECK, id, 1));
    CHECK(Ov006_CountSameCards(&store, LIST_SIDE, id, NULL) == 1);
    CHECK(Ov006_PackDeck(&store) && store.packed.sideCount == 1 && store.packed.side[0] == id);
    CHECK(Ov006_MoveCards(&store, LIST_DECK, LIST_SIDE, id, 1));
    CHECK(Ov006_PackDeck(&store) && store.packed.deckCount == store.deck.deckCount);
    CHECK(!memcmp(store.packed.name, store.deck.name, sizeof store.deck.name));
    for (int i = 0; i < store.packed.deckCount; i++) {
        CHECK(i == 0 || store.packed.deck[i-1] <= store.packed.deck[i]);
        CHECK(--counts[store.packed.deck[i]] >= 0);
    }
    printf("%d owned, %d in deck, moved and restored %d\n", total, store.deck.deckCount, id);
    for (int list = 0; list < LISTS; list++) {
        ClearFilters(&store, list);
        Ov006_SetSortOrder(&store, list, list == LIST_TRUNK ? SORT_NAME : SORT_FRAME);
    }
    CHECK(Ov006_RebuildLists(&store));
    memcpy(store.firstAmounts, store.amounts, sizeof store.amounts);
    _Static_assert(offsetof(CardStore, trunk) == 0x62a0 &&
                   offsetof(CardStore, readingIndex) == 0xca88, "EUR list bounds");
    unsigned char expected[0xca88];
    FILE *file = fopen(argv[3], "rb");
    CHECK(file && fread(expected, 1, sizeof expected, file) == sizeof expected &&
          fgetc(file) == EOF && !fclose(file));
    CHECK(!memcmp(expected, &store.deck, sizeof store.deck));
    for (size_t pos = offsetof(CardStore, trunk); pos < sizeof expected; pos++) {
        if (expected[pos] != ((u8 *)&store)[pos]) {
            fprintf(stderr, "first list difference %zx, EUR %u PC %u\n",
                    pos, expected[pos], ((u8 *)&store)[pos]);
            return 1;
        }
    }
    printf("EUR list bytes matched: %zu\n", sizeof expected - offsetof(CardStore, trunk));
    for (int key = SORT_NAME; key <= SORT_NEW; key++) {
        Ov006_SetSortOrder(&store, LIST_DECK, key);
        CHECK(Ov006_RebuildList(&store, LIST_DECK));
        CHECK(store.copyCounts[LIST_DECK] == store.deck.deckCount);
        for (int i = 1; i < store.shownCounts[LIST_DECK]; i++)
            CHECK(Ov006_CompareCards(store.deckShown+i-1, store.deckShown+i) < 0);
    }
    CHECK(Ov006_SetFilter(&store, LIST_DECK, FILTER_FRAME, FRAME_SPELL));
    CHECK(Ov006_RebuildList(&store, LIST_DECK));
    CHECK(store.copyCounts[LIST_DECK] && store.copyCounts[LIST_DECK] < store.deck.deckCount);
    for (int i = 0; i < store.copyCounts[LIST_DECK]; i++)
        CHECK(Card_GetFrame(store.deckCopies[i].id) == FRAME_SPELL);
    printf("10 sort keys, %d spell copies\n", store.copyCounts[LIST_DECK]);
    CHECK(Ov006_FreeGenres(&store) && !gOv006_Order.genres);
    CHECK(Ov006_ClearList(&store, LIST_DECK, 0) && Ov006_AddDeckToTrunk(&store));
    CHECK(store.amounts[LIST_TRUNK] == total);
    CardData_Free();
    return 0;
}
