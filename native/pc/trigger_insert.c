#include "chain.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern LegacyEvents data_ov002_022ce288;
extern int data_ov002_022cd744[];
_Static_assert(sizeof(PcTrigger) == 24 && offsetof(LegacyEvents, entries[32]) == 0x300 &&
               offsetof(LegacyEvents, secondary_count) == 0x480 &&
               offsetof(LegacyEvents, primary_count) == 0x490, "EUR effect lists");
extern int Ov002_FindCopyByCardId(int player, u32 id);
extern void func_ov002_021b1570(int, int, void *, int);
void func_ov002_021e2e80(int mode, u32 packed, int index, u32 value)
{
    LegacyEvents *events = &data_ov002_022ce288;
    Ov002Duel *duel = &data_ov002_022cf16c;
    if ((index >> 1) == 0)
        index = (u16)Ov002_FindCopyByCardId(packed >> 31, (u16)packed);
    if (!(u16)packed)
        return;
    if (duel->linked && data_ov002_022cd744[duel->turnPlayer] == 2) {
        u16 message[] = {mode, packed, packed >> 16, value, value >> 16, index};
        func_ov002_021b1570(20, -1, message, sizeof message);
        return;
    }
    if (pc_insert_trigger(events->entries + (mode ? 32 : 0), mode ? 16 : 48,
                          mode ? &events->secondary_count : &events->primary_count,
                          mode, packed, index, value) == PC_FULL) {
        fputs("Invalid effect list size\n", stderr);
        abort();
    }
}
