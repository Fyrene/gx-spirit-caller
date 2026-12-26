#include "academy/game/ov013_core.h"
#include "card.h"
#include "resources.h"
#include "shop/game/ov008_core.h"
#include <stdio.h>
#include <string.h>
extern int Tutorial_UpdateShown(void), Puzzle_UpdateShown(void);
extern int Tutorial_TakeCompleted(int), Puzzle_TakeCompleted(int);
extern int Store_GetCollectedPacks(void), Store_GetPresentCount(void);
extern void SysWork_SetTime(unsigned);
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "academy line %d: %s\n", __LINE__, #x); return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    gSave.language = 2;
    gSave.chapter = 3;
    pc_bind_card_tables(&gOv013_Scene.gameText);
    int before = duel_live_bytes(0);
    PcPackTables texts;
    PackText_SetWork(&texts);
    CardData_Load(gSave.language);
    int total = 0;
    for (int language = 1; language <= 5; language++) {
        PackText_Load(language);
        for (int pack = 1; pack <= 26; pack++) {
            CHECK(*PackText_GetName(pack) && *PackText_GetText(pack));
            if (language != 1) continue;
            int cards[60];
            int n = Pack_ListCards(pack, cards, 60);
            CHECK(n > 0 && n < 60 && cards[n] == 0);
            CHECK(Pack_ListCards(pack, cards, n - 1) == -1);
            for (int i = 0; i < n; i++) {
                CHECK(!i || cards[i] > cards[i-1]);
                CHECK(Card_GetPack(cards[i]) == (unsigned)pack);
                CHECK(Card_GetRarity(cards[i]) <= 4);
            }
            total += n;
        }
    }
    PackText_LoadNames(2);
    CHECK(!texts.descriptions && *PackText_GetName(1));
    PackText_Load(-1);
    CHECK(total == 1391);
    SysWork_SetTime(0);
    gSave.shopDay = SysWork_GetDay();
    gSave.packs[1].state = PACK_OLD; /* already on sale, unlike row zero */
    gSave.packs[1].stock = 1;
    gSave.packs[1].rarities[0] = 3;
    Ov008_FindPacksOnSale();
    Ov008_LoadPacks();
    CHECK(gOv008_Shop.packCount >= 4 && gOv008_Shop.hadStock);
    CHECK(gOv008_Shop.packs[0].stock == 50 && gOv008_Shop.packs[1].stock == 1);
    CHECK(gOv008_Shop.packs[0].id == 1 && gOv008_Shop.packs[1].id == 2);
    Ov008_OrderAll();
    CHECK(gOv008_CopiesPage.total == 50 * PACK_PRICE);
    CHECK(Ov008_GetOrderedCount(0) == 50);
    CHECK(gOv008_CopiesPage.marks[0] == 0xffffffffu && gOv008_CopiesPage.marks[1] == 0x3ffff);
    Ov008_OrderNone();
    CHECK(gOv008_CopiesPage.total == 0);
    gOv008_Shop.packs[0].ordered[0] = 1u << 31;
    gOv008_Shop.packs[0].ordered[1] = 1;
    gOv008_Shop.packs[0].rarities[1] = 1u << 30;
    gOv008_Shop.packs[0].rarities[2] = 2;
    gOv008_PackList.column = 1;
    Ov008_OrderAll();
    CHECK(gOv008_CopiesPage.total == 3 * PACK_PRICE);
    gOv008_OpeningPage.count = 3;
    for (int copy = 0; copy < 3; copy++) {
        u16 hand[5];
        CHECK(Ov008_GetBoughtPack(copy) == (copy == 2));
        CHECK(Ov008_GetBoughtCopy(copy) == copy % 2);
        Ov008_DealCards(hand, copy);
        CHECK(Script_GetSharedValue(SHARED_RARITY) == copy + 1);
        for (int i = 0; i < 5; i++) {
            CHECK(Card_GetPack(hand[i]) == 1u + (copy == 2));
            unsigned rarity = Card_GetRarity(hand[i]);
            CHECK(i < 4 ? rarity == 0 : copy == 2 ? (rarity == 1 || rarity == 2)
                                                  : rarity == 4u - copy);
            for (int j = 0; j < i; j++) CHECK(hand[i] != hand[j]);
        }
    }
    CHECK(!gOv008_Shop.packs[0].rarities[1] && !gOv008_Shop.packs[0].rarities[2]);
    CHECK(!gOv008_Shop.packs[1].rarities[0]);
    Ov008_RemoveBoughtCopies();
    CHECK(gOv008_Shop.packs[0].stock == 48 && !gOv008_Shop.packs[1].stock);
    CHECK(!Ov008_GetOrderedCount(0) && !Ov008_GetOrderedCount(1));
    CardData_Free();
    CHECK(duel_live_bytes(0) == before);
    printf("packs 26 languages 5 cards %d OK\n", total);
    CHECK(Tutorial_UpdateShown());
    CHECK(Puzzle_UpdateShown());
    CHECK(!Tutorial_UpdateShown() && !Puzzle_UpdateShown());
    CHECK(duel_live_bytes(0) == before);
    gSave.tutorialComplete = 1;
    gSave.puzzlesComplete = 2;
    CHECK(Tutorial_TakeCompleted(0) && !Tutorial_TakeCompleted(0));
    CHECK(!Puzzle_TakeCompleted(0) && Puzzle_TakeCompleted(1) && !Puzzle_TakeCompleted(1));
    CHECK(gSave.tutorialCompleteSaid == 1 && gSave.puzzlesCompleteSaid == 2);
    char path[64];
    Academy_GetScriptPath(11, path);
    CHECK(!strcmp(path, "/BSC/ACDM_KABAYAMA_1ST.bysc"));
    Academy_GetScriptPath(0, path);
    CHECK(!strcmp(path, "/BSC/ACDM_SHOP_NO.bysc"));
    gSave.packs[25].percent = 80;
    CHECK(Store_GetCollectedPacks() == (1 << 25));
    SysWork_SetTime(0);
    gSave.spentAtTome = 5000;
    gSave.spentElsewhere = 10000;
    CHECK(Store_GetClerk() && Store_GetPresentCount() == (Store_GetClerk() == 1 ? 1 : 2));
    printf("academy tutorial %08x puzzles %08x completion %d/%d clerk %d OK\n",
           gSave.tutorialShown[0], gSave.puzzlesShown[0], gSave.tutorialCompleteSaid,
           gSave.puzzlesCompleteSaid, Store_GetClerk());
    return 0;
}
