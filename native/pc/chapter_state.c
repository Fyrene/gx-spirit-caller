#include "map_schedule.h"
#include "chapter_state.h"
#include <stddef.h>
#include <string.h>

/* ARM extracts these fields with shifts that can overflow a signed int
 * in C. The EUR bitfield and signed byte already encode both results. */
_Static_assert(offsetof(SystemWork, place) == 0x8d6 && offsetof(Save, level) == 0xa52 &&
               offsetof(SharedState, unkbb8) == 0xbb8 && sizeof(gSharedState.unkbb8) == sizeof(unsigned),
               "EUR chapter fields");
unsigned SysWork_GetDuelResult(void) { return SYSTEM_WORK()->duelResult; }
int SysWork_GetPlace(void) { return SYSTEM_WORK()->place; }

extern void Card_Give(int id, int amount);

unsigned Save_GetSchoolLevel(void) { return gSave.level; }

/* All three call sites test whether the serialized reference is zero.
 * Never read the next word (unkbbc) as the high half of a pointer. */
unsigned Duel_GetOpponentSummonFlagForThreeCards(void) {
    unsigned value;
    memcpy(&value, &gSharedState.unkbb8, sizeof value);
    return value;
}

void Card_GiveWithData(int card, int count) {
    CardData_Load(gSave.language);
    Card_Give(card, count);
    CardData_Free();
}
