/* Ov002_CanActivateDivineWrath: guard chain on arg1 (null, IsValue12D3Or147E, then
 * if arg1's field5 (bits1-5 of +2) >= 5 requires Card_IsMonster AND
 * Card_IsEffectMonster on arg1->f0), plus field5==13 excluded, then tail-call
 * func_ov002_021ff354(self, arg1). */
#include "duel_trigger.h"

extern int IsValue12D3Or147E(int a0);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
struct F021ff354_Self;
extern int func_ov002_021ff354(struct F021ff354_Self *self, int unused);

int Ov002_CanActivateDivineWrath(void *self, const PcTrigger *arg1) {
    unsigned int field5;

    if (arg1 == 0)
        return 0;
    if (IsValue12D3Or147E(arg1->id) != 0)
        return 0;

    field5 = arg1->slot;
    if (field5 >= 5) {
        if (Card_IsMonster(arg1->id) == 0)
            return 0;
        if (Card_IsEffectMonster(arg1->id) == 0)
            return 0;
    }

    field5 = arg1->slot;
    if (field5 == 13)
        return 0;

    return func_ov002_021ff354(self, arg1 != 0);
}

#include "checks.h"

int check_Ov002_CanActivateDivineWrath(void *card, void *context)
{
    return Ov002_CanActivateDivineWrath(card, context);
}
