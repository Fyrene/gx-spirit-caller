#include "summon.h"
#include "effect_walk.h"
int func_ov002_02256150(Ov002Node *e, void *context) {
    (void)context;
    switch (e->kind) {
    case 2:
        return e->pair == 0x1598;
    case 10:
    case 11:
        return 1;
    case 6:
    case 7:
        return (e->unk2 & 1) > 0;
    default:
        return 0;
    }
}
