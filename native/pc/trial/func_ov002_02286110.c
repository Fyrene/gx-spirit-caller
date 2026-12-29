#include "summon.h"
#include "game/ov002_core.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int Ov002_AiSimulateSummon(int a, int b, u16 c, int n, u16 *entries);
extern void Ov002_ComputeCardStats(int a, int b, Ov002CardStats *out);
extern int Ov002_GetSlotDefense(int a, int b);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int id);
#include "fusion.h"
void Ov002_AiPredictSummonedStats(int a, int id, int n, u16 *entries, Ov002CardStats *out) {
    char buf[0xc8];
    int slot;
    Ov002_AiSaveMonsterRows(buf, a);
    slot = Ov002_AiSimulateSummon(a, id, 0, n, entries);
    if (slot >= 0) {
        if (gOv002_Selection.flags & 1) {
            switch (id) {
            case 0x18b4:
                gOv002_Duel.players[a & 1].slots[slot].counter =
                    gOv002_Selection.list[0] * 0x2bc;
                break;
            case 0x18fb: {
                int value = pc_fusion_work.value;
                if (value > 0xffff)
                    value = 0xffff;
                gOv002_Duel.players[a & 1].slots[slot].counter = value;
                break;
            }
            case 0x1a4e:
                gOv002_Duel.players[a & 1].slots[slot].counter = pc_fusion_work.count;
                break;
            }
        }
        Ov002_ComputeCardStats(a, slot, out);
        gOv002_Duel.players[a & 1].slots[slot].value = 1;
        out->defense = Ov002_GetSlotDefense(a, slot);
    } else {
        out->id = id;
        out->unk08 = Card_GetAttribute(id);
        out->unk10 = Card_GetLevel(id);
        out->kind = Card_GetType(id);
        out->attack = Card_GetAttack(id);
        out->defense = Card_GetDefence(id);
    }
    Ov002_AiRestoreMonsterRows(buf, a);
}
