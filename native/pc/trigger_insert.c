#include "chain.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern LegacyEvents gOv002_Chain;
extern int gOv002_PlayerTypes[];
_Static_assert(sizeof(PcTrigger) == 24 && offsetof(LegacyEvents, entries[32]) == 0x300 &&
               offsetof(LegacyEvents, secondary_count) == 0x480 &&
               offsetof(LegacyEvents, primary_count) == 0x490, "EUR effect lists");
extern int Ov002_FindCopyByCardId(int player, u32 id);
extern void Ov002_SendLinkMessage(int, int, void *, int);
void Ov002_QueuePackedEffect(int mode, u32 packed, int index, u32 value)
{
    LegacyEvents *events = &gOv002_Chain;
    Ov002Duel *duel = &gOv002_Duel;
    if ((index >> 1) == 0)
        index = (u16)Ov002_FindCopyByCardId(packed >> 31, (u16)packed);
    if (!(u16)packed)
        return;
    if (duel->linked && gOv002_PlayerTypes[duel->turnPlayer] == 2) {
        u16 message[] = {mode, packed, packed >> 16, value, value >> 16, index};
        Ov002_SendLinkMessage(20, -1, message, sizeof message);
        return;
    }
    if (pc_insert_trigger(events->entries + (mode ? 32 : 0), mode ? 16 : 48,
                          mode ? &events->secondary_count : &events->primary_count,
                          mode, packed, index, value) == PC_FULL) {
        fputs("Invalid effect list size\n", stderr);
        abort();
    }
}
