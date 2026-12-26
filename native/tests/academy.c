#include "academy/game/ov013_core.h"
#include "card.h"
#include "resources.h"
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
