#include "map_schedule.h"
#include <stdlib.h>
#include <string.h>

extern int Duelist_GetPerson(int id);
extern void Card_Give(int id, int amount);

unsigned Save_GetSchoolLevel(void) { return gSave.level; }

/* All three call sites test whether the serialized reference is zero.
 * Never read the next word (unkbbc) as the high half of a pointer. */
unsigned func_02017290(void) {
    unsigned value;
    memcpy(&value, gSharedState.padbb8, sizeof value);
    return value;
}

void Card_GiveWithData(int card, int count) {
    CardData_Load(gSave.language);
    Card_Give(card, count);
    CardData_Free();
}

void Spirit_Obtain(int id) {
    static const u16 cards[18] = {
        4046,4051,4530,4546,4547,5705,5975,6411,6413,
        6428,6429,6589,6604,6703,6799,6880,6314,5811
    };
    int index = Duelist_GetPerson(id) - 68;
    if ((unsigned)index >= 18)
        abort();
    gSave.anySpirit |= 1u << index;
    Card_GiveWithData(cards[index], 1);
}
