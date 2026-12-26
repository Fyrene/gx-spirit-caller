#include "game/ov000_story.h"
#include "resources.h"
#include "story_scene.h"
#include "card.h"
#include <stdio.h>
#include <string.h>

#define REQUIRE(x) do { if (!(x)) {fprintf(stderr, "check failed at %d: %s\n", __LINE__, #x); return 1;} } while (0)
#include <stdlib.h>
#include "map_route.inc"
_Static_assert(sizeof(Instruction) == 12 && sizeof(ScriptWork) == 32, "EUR formats");
int main(int argc, char **argv) {
    unsigned char bytes[8760];
    REQUIRE(argc == 3 && card_open_eur(argv[1]));
    REQUIRE(!check_grid());
    FILE *f = fopen(argv[2], "rb");
    REQUIRE(f && fread(bytes, sizeof bytes, 1, f) && fgetc(f) == EOF && !fclose(f));
    REQUIRE(pc_read_map_exit(bytes, 544));
    int live = duel_live_bytes(0);
    Script *vm = &gOv000_Script;
    memcpy(vm->stack, bytes + 544, sizeof vm->stack);
    memcpy(vm->state.bases, bytes + 8544, sizeof vm->state.bases);
    memcpy(&vm->state.sp, bytes + 8564, 4);
    memcpy(&vm->state.pc, bytes + 8568, 4);
    memcpy(data_02105884, bytes + 8592, 128);
    REQUIRE(vm->state.pc == 22 && vm->state.sp == 5 && data_02105884[0] == 0);
    vm->state.code = File_Load("BSC/U69_S0000_FASTINP.bysc", 4, 0);
    REQUIRE(duel_block_length(vm->state.code) == 59 * sizeof(Instruction));
    Portrait *p = gOv000_Portraits;
    memcpy(&p->pictureOffset, bytes + 8720, 8 * sizeof(int));
    memcpy(&p->flags, bytes + 8752, 4);
    memcpy((char *)p + offsetof(Portrait, flags) + 4, bytes + 8756, 4);
    REQUIRE(p->person == 69 && p->animated && p->expression < EXPRESSIONS);
    SpriteFiles files = {"/Bustup/bu069.LZNCER", "/Bustup/bu069.LZNANR", NULL, NULL};
    pc_load_cell_set(&p->animations, &p->cells, p->sprites, EXPRESSIONS * PARTS,
                     0, 0, ENGINE_SUB, &files, 0, 0, p->loaded);
    for (int tick = 43372; !Ov000_IsScriptDone(); tick++) {
        REQUIRE(tick < 43410 && Ov000_GetScript() && !Ov000_IsScriptPaused());
        Ov000_StepScript();
        Ov000_UpdatePortrait(p);
        printf("%d %d %d %d %u %u %u %u %u\n", tick, vm->state.sp, vm->state.pc,
               SCRIPT_WORK()->nextScene, SCRIPT_WORK()->duelPlace, SCRIPT_WORK()->duelist,
               (unsigned)p->x, (unsigned)p->y, p->moveTime);
    }
    REQUIRE(vm->state.pc == 0 && vm->state.sp == 1 && !Ov000_IsPortraitMoving(p));
    SpriteSet_Free(p->animations, p->sprites, p->loaded);
    duel_free(vm->state.code);
    vm->state.code = NULL;
    REQUIRE(live == duel_live_bytes(0));
    return 0;
}
