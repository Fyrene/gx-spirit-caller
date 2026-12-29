#include "game/ov000_story.h"
#include "resources.h"
#include "story_scene.h"
#include "card.h"
#include <stdio.h>
#include <string.h>

#define REQUIRE(x) do { if (!(x)) {fprintf(stderr, "check failed at %d: %s\n", __LINE__, #x); return 1;} } while (0)
#include <stdlib.h>
#define CHECK REQUIRE
#include "sound.inc"
#undef CHECK
#include "map_route.inc"
#include "story_services.inc"
#include "schedule.inc"
#include "story_code.inc"
#include "chapters.inc"
#include "map_scene.inc"
_Static_assert(sizeof(Instruction) == 12 && sizeof(ScriptWork) == 32, "EUR formats");
int main(int argc, char **argv) {
    unsigned char bytes[8760];
    REQUIRE(argc == 3 && card_open_eur(argv[1]));
    REQUIRE(!check_sound());
    REQUIRE(!check_grid());
    REQUIRE(!check_schedule());
    REQUIRE(!check_story_code());
    REQUIRE(!check_story_services());
    REQUIRE(!check_chapters());
    REQUIRE(!check_encounter());
    FILE *f = fopen(argv[2], "rb");
    REQUIRE(f && fread(bytes, sizeof bytes, 1, f) && fgetc(f) == EOF && !fclose(f));
    REQUIRE(pc_read_map_exit(bytes, 544));
    int live = duel_live_bytes(0);
    Script *vm = &gOv000_Script;
    /* This independent snapshot contains the stack, bases, sp and pc.
     * Do not inherit the idle state of the preceding resource test. */
    *vm = (Script){0};
    memcpy(vm->stack, bytes + 544, sizeof vm->stack);
    memcpy(vm->state.bases, bytes + 8544, sizeof vm->state.bases);
    memcpy(&vm->state.sp, bytes + 8564, 4);
    memcpy(&vm->state.pc, bytes + 8568, 4);
    memcpy(gSave_ScriptFlags, bytes + 8592, 128);
    REQUIRE(vm->state.pc == 22 && vm->state.sp == 5 && gSave_ScriptFlags[0] == 0);
    vm->state.code = Story_LoadDuelistScript(SCRIPT_WORK()->duelist, SCRIPT_FASTINP);
    REQUIRE(duel_block_length(vm->state.code) == 59 * sizeof(Instruction));
    Portrait *p = gOv000_Portraits;
    REQUIRE(Ov000_InitPortraits());
    SpriteList_Create(2);
    memcpy(&p->pictureOffset, bytes + 8720, 8 * sizeof(int));
    memcpy(&p->flags, bytes + 8752, 4);
    memcpy((char *)p + offsetof(Portrait, flags) + 4, bytes + 8756, 4);
    REQUIRE(p->person == 69 && p->animated && p->expression < EXPRESSIONS);
    SpriteFiles files = {"/Bustup/bu069.LZNCER", "/Bustup/bu069.LZNANR", NULL, NULL};
    pc_load_cell_set(&p->animations, &p->cells, p->sprites, EXPRESSIONS * PARTS,
                     0, 0, ENGINE_SUB, &files, 0, 0, p->loaded);
    int pos[2] = {FX(128), FX(96)};
    SpriteList_Clear(ENGINE_SUB);
    REQUIRE(SpriteList_AddAnimation(ENGINE_SUB, p->sprites[0], pos, 0, 0, NULL, 17, 0,
                                    p->pictureOffset, p->paletteOffset, 0, 0));
    SpriteList_Send(ENGINE_SUB);
    for (int tick = 43372; !Ov000_IsScriptDone(); tick++) {
        REQUIRE(tick < 43410 && Ov000_GetScript() && !Ov000_IsScriptPaused());
        SpriteList_Clear(ENGINE_SUB);
        Ov000_UpdateStory();
        SpriteList_Send(ENGINE_SUB);
        printf("%d %d %d %d %u %u %u %u %u\n", tick, vm->state.sp, vm->state.pc,
               SCRIPT_WORK()->nextScene, SCRIPT_WORK()->duelPlace, SCRIPT_WORK()->duelist,
               (unsigned)p->x, (unsigned)p->y, p->moveTime);
    }
    REQUIRE(vm->state.pc == 0 && vm->state.sp == 1 && !Ov000_IsPortraitMoving(p));
    REQUIRE(!Ov000_FreePortrait(p) && !Ov000_FreePortrait(p));
    SpriteList_Clear(ENGINE_SUB);
    SpriteList_Free(ENGINE_SUB);
    Ov000_InitScreens();
    Ov000_FadeOut(0, 16);
    REQUIRE(gOv000_Screens.fade.left == 239);
    for (int frame = 1; frame < 16; ++frame) {
        REQUIRE(!Ov000_IsFadeOver());
        Ov000_UpdateScreens();
    }
    REQUIRE(Ov000_IsFadeOver());
    REQUIRE(gOv000_Screens.states[0].brightness == -15);
    REQUIRE(gOv000_Screens.states[1].brightness == -15);
    REQUIRE(*REG_MASTER_BRIGHT == *REG_DB_MASTER_BRIGHT);
    REQUIRE(*REG_MASTER_BRIGHT == 0x800f);
    Ov000_FadeIn(1, 16);
    REQUIRE(gOv000_Fade.left == 239 && gOv000_Screens.states[0].brightness == 16);
    REQUIRE(*REG_MASTER_BRIGHT == 0x4010 && *REG_DB_MASTER_BRIGHT == 0x4010);
    for (int frame = 1; frame < 16; ++frame)
        Ov000_UpdateScreens();
    REQUIRE(Ov000_IsFadeOver());
    duel_free(vm->state.code);
    vm->state.code = NULL;
    REQUIRE(live == duel_live_bytes(0));
    REQUIRE(!check_map_scene());
    return 0;
}
