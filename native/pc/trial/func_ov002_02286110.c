#include "summon.h"
#include "game/ov002_core.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int func_ov002_02285a9c(int a, int b, u16 c, int n, u16 *entries);
extern void Ov002_ComputeCardStats(int a, int b, Ov002CardStats *out);
extern int Ov002_GetSlotDefense(int a, int b);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int id);
#include "fusion.h"
void func_ov002_02286110(int a, int id, int n, u16 *entries, Ov002CardStats *out) {
    char buf[0xc8];
    int slot;
    func_ov002_02285984(buf, a);
    slot = func_ov002_02285a9c(a, id, 0, n, entries);
    if (slot >= 0) {
        if (data_ov002_022cd300.flags & 1) {
            switch (id) {
            case 0x18b4:
                data_ov002_022cf16c.players[a & 1].slots[slot].counter =
                    data_ov002_022cd300.list[0] * 0x2bc;
                break;
            case 0x18fb: {
                int value = pc_fusion_work.value;
                if (value > 0xffff)
                    value = 0xffff;
                data_ov002_022cf16c.players[a & 1].slots[slot].counter = value;
                break;
            }
            case 0x1a4e:
                data_ov002_022cf16c.players[a & 1].slots[slot].counter = pc_fusion_work.count;
                break;
            }
        }
        Ov002_ComputeCardStats(a, slot, out);
        data_ov002_022cf16c.players[a & 1].slots[slot].value = 1;
        out->defense = Ov002_GetSlotDefense(a, slot);
    } else {
        out->id = id;
        out->unk08 = Card_GetAttribute(id);
        out->unk10 = Card_GetLevel(id);
        out->kind = Card_GetType(id);
        out->attack = Card_GetAttack(id);
        out->defense = Card_GetDefence(id);
    }
    func_ov002_022859b4(buf, a);
}
