#include "deck/game/ov006_core.h"
#include "card.h"
#include "card_storage.h"
#include "save/game_save.h"
#include <stdio.h>
#include "resources.h"
#include "story_scene.h"
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"deck:%d %s\n", __LINE__, #x); return 1; } } while (0)
_Static_assert(sizeof(Deck) == 292 && offsetof(Deck, deck) == 40 &&
               sizeof(CardEntry) == 4, "EUR deck and list entries");
static CardStore store;
static int counts[8192];

int main(int argc, char **argv) {
    CHECK((argc == 4 || argc == 6) && card_open_eur(argv[1]));
    CHECK(pc_backup_open_readonly(argv[2]) && Save_CheckBackup() && Save_Read());
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    CHECK(Ov006_InitStoreForDeckEdit(&store));
    CHECK(store.related && tables.extra && gOv006_Order.genres);
    CHECK(Deck_GetOwnedPercent(&store.deck) == 100);
    CHECK(store.deck.deckCount >= MIN_DECK && store.deck.deckCount <= MAX_DECK);
    int total = store.amounts[LIST_TRUNK] + store.amounts[LIST_DECK];
    _Static_assert(offsetof(CardStore, trunk) == 0x62a0 &&
                   offsetof(CardStore, readingIndex) == 0xca88, "EUR list bounds");
    unsigned char expected[0xca88];
    FILE *file = fopen(argv[3], "rb");
    CHECK(file && fread(expected, 1, sizeof expected, file) == sizeof expected &&
          fgetc(file) == EOF && !fclose(file));
    CHECK(!memcmp(expected, &store, offsetof(CardStore, shownKind)));
    printf("recipes %d own, %d sample\n", store.ownCount, store.sampleCount);
    if (store.ownCount) {
        CHECK(store.ownCount == 3 && store.ownPercents[0] == 100 && store.ownPercents[31] == 100 &&
              store.ownPercents[49] == 100 && !Ov006_HasRecipe(&store, RECIPE_OWN, 17, 0));
    }
    for (size_t pos = offsetof(CardStore, trunk); pos < sizeof expected; pos++) {
        if (expected[pos] != ((u8 *)&store)[pos]) {
            fprintf(stderr, "first list difference %zx, EUR %u PC %u\n",
                    pos, expected[pos], ((u8 *)&store)[pos]);
            return 1;
        }
    }
    printf("EUR list bytes matched: %zu\n", sizeof expected - offsetof(CardStore, trunk));
    CHECK(store.amounts[LIST_TRUNK] == store.firstAmounts[LIST_TRUNK]);
    CHECK(store.amounts[LIST_DECK] == store.deck.deckCount);
    CHECK(total == 40 || total == 45);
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
    CHECK(Ov006_RebuildLists(&store));
    unsigned loaded = 0;
    for (int i = 0; i < SAMPLE_RECIPES; i++) {
        Deck sample;
        if (Recipe_Load(RECIPE_SAMPLE, i, &sample)) {
            CHECK(sample.name[0] && sample.deckCount <= MAX_DECK && sample.deckCount > 0);
            int percent = Deck_GetOwnedPercent(&sample);
            CHECK(percent >= 0 && percent <= 100);
            loaded++;
        }
    }
    printf("%u sample files loaded\n", loaded);
    CHECK(loaded == SAMPLE_RECIPES);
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
    CHECK(!Recipe_Save(RECIPE_OWN, 1, &store.deck));
    CHECK(!Recipe_Delete(RECIPE_OWN, 0));
    if (argc == 6) {
        CHECK(pc_backup_close() && pc_copy_campaign(argv[2], argv[4]));
        FILE *ref = fopen(argv[5], "rb");
        u8 pc[4096], ds[4096];
        for (unsigned pos = 0; pos < PC_BACKUP_SIZE; pos += sizeof pc) {
            CHECK(ref && fread(ds, 1, sizeof ds, ref) == sizeof ds);
            CHECK(pc_backup_read(pos, pc, sizeof pc) && !memcmp(pc, ds, sizeof pc));
        }
        CHECK(fgetc(ref) == EOF && !fclose(ref));
        CHECK(!Recipe_IsAvailable(RECIPE_OWN, 17));
        CHECK(!Recipe_Save(RECIPE_OWN, 50, &store.deck));
        CHECK(Ov006_SaveRecipe(&store, 17) && Recipe_IsAvailable(RECIPE_OWN, 17));
        CHECK(Ov006_DeleteRecipe(&store, 31) && !Recipe_IsAvailable(RECIPE_OWN, 31));
        CHECK(pc_backup_close() && pc_backup_open_readonly(argv[4]) && Save_CheckBackup() && Save_Read());
        Deck saved;
        CHECK(Recipe_Load(RECIPE_OWN, 17, &saved) && !memcmp(&saved, &store.packed, sizeof saved));
        CHECK(!Recipe_Load(RECIPE_OWN, 31, &saved) && !Recipe_IsAvailable(RECIPE_OWN, 31));
        CHECK(Recipe_IsAvailable(RECIPE_OWN, 0) && Recipe_IsAvailable(RECIPE_OWN, 49));
        puts("EUR repair matched, saved 17, erased 31, retained 0 and 49");
    }
    CHECK(Ov006_FinishStoreForDeckEdit(&store) && !store.related && !gOv006_Order.genres);
    Deck written;
    pc_get_player_deck(&written);
    CHECK(!memcmp(&written, &store.packed, sizeof written));
    CHECK(Ov006_ClearList(&store, LIST_DECK, 0) && Ov006_AddDeckToTrunk(&store));
    CHECK(store.amounts[LIST_TRUNK] == total);
    GameText_Free();
    CardData_Free();
    CHECK(!tables.extra && pc_backup_close());
    return 0;
}
