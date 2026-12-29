#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "game/ov002_duel.h"
#include "duel_trigger.h"
#include "command_queue.h"
#include "links/dispatch.h"
#include "effects/effects.h"
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "check failed at line %d: %s\n", __LINE__, #c); abort(); } } while (0)
extern PcCommandQueue gOv002_CommandQueue;
int main(void) {
    Ov002Duel *d = &gOv002_Duel;
    PcCommandQueue *q = &gOv002_CommandQueue;
    for (int p = 0; p < 2; ++p) {
        memset(d, 0, sizeof *d);
        *q = (PcCommandQueue){.active = 1};
        d->selectedPlayer = p;
        PcTrigger t = {.id = 0x0fee, .side = 1-p, .mode = 0};
        CHECK(Ov002_FindEffectRecord(&t)->start == Start_Ov002_StartCocoonOfEvolution);
        CHECK(pc_chain_dispatch(&t, NULL, 0) == 1);
        CHECK((d->players[p].slots[11].flags & (1u << 17)) != 0);
        CHECK((d->players[1-p].slots[11].flags & (1u << 17)) == 0);
        CHECK(q->count == 1 && q->entries[0].number == (0x22 | (p ? 0x8000 : 0)));
        CHECK(q->entries[0].kind == 17 && q->entries[0].id == 1);
        CHECK(pc_chain_dispatch(&t, NULL, 0) == 1 && q->count == 1);
        t = (PcTrigger){.id = 0x1445, .side = p, .copy = 6+p, .mode = 0};
        CHECK(Ov002_FindEffectRecord(&t)->choose == Choose_Ov002_ChooseFieldTargetAfterThreeEffects);
        CHECK(pc_chain_dispatch(&t, NULL, 1) == 1 && q->count == 1);
    }
    puts("4 original table dispatch paths passed, including idempotence");
    return 0;
}
