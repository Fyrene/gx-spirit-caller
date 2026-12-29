#include "list_owner.h"
_Static_assert(offsetof(LegacyEvents, reactions.count) == 0x5d4, "reaction count");
#include "posture.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_SendLinkMessage(int a, int b, void *c, int n);
extern void Ov002_RecordEvent(int a, u32 b);
extern int Ov002_RunSummonResponses(void);
int Ov002_RunSummonResponseEvent(int a) {
    SummonPacket m = {0};
    switch (gOv002_Selection.phase) {
    case 3:
        if (gOv002_Chain.secondary_count > 1) {
            gOv002_Selection.phase = 8;
            return 0;
        }
        if (gOv002_Duel.players[gOv002_Selection.player & 1]
                .slots[gOv002_Selection.slot]
                .card.id == 0)
            return 1;
        gOv002_Selection.part1 = 0;
        gOv002_Selection.part2 = 0;
        gOv002_Selection.phase++;
        if (gOv002_Duel.linked != 0 &&
            gOv002_PlayerTypes[gOv002_Duel.turnPlayer] == 2) {
            Ov002_SendLinkMessage(0x16, -1, &gOv002_Selection, sizeof gOv002_Selection);
            gOv002_Selection.flag0 = 0;
            gOv002_Selection.flag6 = 0;
            return 0;
        }
        /* fall through */
    case 4:
        gOv002_Chain.reactions.count = 0;
        m.player = gOv002_Selection.player;
        m.slot = gOv002_Selection.slot;
        m.id = (gOv002_Duel.players[m.player & 1].slots[m.slot].card.index * 2) +
               gOv002_Duel.players[m.player & 1].slots[m.slot].card.player;
        m.flag15 = gOv002_Duel.players[m.player & 1].slots[m.slot].active & 1;
        m.flag14 = gOv002_Duel.players[m.player & 1].slots[m.slot].value & 1;
        m.flag16 = (gOv002_Selection.flags & 0x10) > 0;
        m.flag17 = (gOv002_Selection.flags & 1) > 0;
        m.type = gOv002_Selection.distinct;
        Ov002_RecordEvent((u16)a, summon_payload(m));
        gOv002_Selection.phase = 7;
        /* fall through */
    case 7:
        if (Ov002_RunSummonResponses() == 0)
            gOv002_Selection.phase = 8;
        return 0;
    }
    return 1;
}
