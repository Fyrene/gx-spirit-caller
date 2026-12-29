#pragma once
#include "trial/summon.h"
#include <string.h>
int Ov002_AiChooseSummonPosition(int player, int id, int active, int count, u16 *entries, int mode);
typedef struct {
    u32 id : 9, player : 1, slot : 4, flag14 : 1, flag15 : 1, flag16 : 1, flag17 : 1, type : 2,
        rest : 12;
} SummonPacket;
_Static_assert(sizeof(SummonPacket) == sizeof(u32), "summon command payload");
static inline u32 summon_payload(SummonPacket packet) {
    u32 word;
    memcpy(&word, &packet, sizeof word);
    return word;
}
