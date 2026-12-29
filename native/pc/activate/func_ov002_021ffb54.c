#include <stdlib.h>
#include "game/ov002_duel.h"

typedef struct {
    unsigned short field_00;
    unsigned short player : 1;
    unsigned short pad : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
} obj_021ffb54_t;

extern int Ov002_CountFreeMonsterZonesFor(obj_021ffb54_t *p, int idx);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int a, int b);

int Ov002_CanActivateSummonSheepOrLambTokens(obj_021ffb54_t *p) {
    int need = 0;
    int id;

    if (p->field_00 != 0x12d2) {
        if (p->field_00 == 0x1710) {
            id = 0x1730;
            need = 2;
        } else abort(); /* Not a registered card for this predicate. */
    } else {
        id = 0x14f9;
        need = 4;
    }

    if (p->kind != 0x23) {
        if ((gOv002_Duel.players[p->player & 1].slots[11].flags >> 16) & 1) {
            return 0;
        }
    }

    if (Ov002_CountFreeMonsterZonesFor(p, p->player) < need) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(p->player) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(p->player, id) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateSummonSheepOrLambTokens(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSummonSheepOrLambTokens(card);
}
