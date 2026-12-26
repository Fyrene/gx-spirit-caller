#include "ai.h"
typedef unsigned short u16;
struct Node { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 p4:6; u16 index:9; u16 last:1; u16 tail[7]; int f20; };
extern const CardFunctionEntry data_ov002_022c9ad0[];
extern int func_ov002_021afbc4(void);
extern int func_ov002_021afbd4(int idx);
extern int Ov002_FindInDeckById(int player,int arg1);
extern int Ov002_FindLastInGraveById(int player,int arg1);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CanChangeBattlePosition(int,int);
extern int Ov002_CanFlipSummon(int a,int b);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern int Ov002_CountFittingSlotsOf(struct Node *self,int side);
extern void func_ov002_02259774(int bit0,int val5,int val8,int flag);
extern void func_ov002_02259ee8(int arg0,int arg1,int arg2,int arg3);
extern int func_ov002_02280980(int arg0);

static inline int CountTargets(int player, int slot, int id, Ov002CardWord *entry, int opponent) {
    struct Node n = {0};
    n.id = id;
    n.owner = player;
    n.slot = slot;
    n.index = entry->index * 2 + entry->player;
    n.mode = 1;
    return Ov002_CountFittingSlotsOf(&n, opponent);
}

int func_ov002_02297d68(int player) {
    Ov002Player *owner = &data_ov002_022cf16c.players[player & 1];
    unsigned i;
    const CardFunctionEntry *rec = data_ov002_022c9ad0;
    for (i = 0; i < 0x114; i++, rec++)
        if (func_ov002_02297158(player, rec)) return 1;
    if (Ov002_ListCards(player, 0xfffe, 13)) {
        while (func_ov002_021afbc4() > 0) {
            int id = func_ov002_021afbd4(0);
            int idx = Ov002_FindInDeckById(player, id);
            func_ov002_02259ee8(player, 13, id, idx < 0 ? 0 :
                owner->deck[idx].player +
                (owner->deck[idx].index << 1));
            return 1;
        }
    }
    if (Ov002_ListCards(player, 0xfffe, 14)) {
        while (func_ov002_021afbc4() > 0) {
            int id = func_ov002_021afbd4(0);
            int idx = Ov002_FindLastInGraveById(player, id);
            func_ov002_02259ee8(player, 14, id, idx < 0 ? 0 :
                owner->grave[idx].player +
                (owner->grave[idx].index << 1));
            return 1;
        }
    }
    if (Ov002_CountActiveCards(0x166c)) return 0;
    {
        int id;
        int opponent = 1 - player;
        int j;
        for (j = 0; j <= 4; j++) {
            Ov002CardWord *entry = &owner->slots[j].card;
            id = entry->id;
            if (!Ov002_CanChangeBattlePosition(player, j)) continue;
            if (Ov002_CanFlipSummon(player, j)) {
                int ok = 0;
                switch (id) {
                case 0x11d8: case 0x12a1: case 0x1533: case 0x16fa: case 0x19f1:
                    ok = 1;
                    break;
                case 0xffa: case 0x1086: case 0x119b: case 0x11c3: case 0x1200: case 0x1227:
                case 0x13ab: case 0x13b0: case 0x1413: case 0x14cd: case 0x14ce: case 0x152a:
                case 0x152b: case 0x152e: case 0x16ba: case 0x179a: case 0x17e0: case 0x186e:
                case 0x1877: case 0x18b5: case 0x18ba: case 0x18bb: case 0x18bf: case 0x18c0:
                case 0x18c1: case 0x18c2:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                case 0x1331: case 0x1369:
                    ok = func_ov002_02280980(player) < 0;
                    break;
                case 0x11f5:
                    ok = owner->handCount < 5;
                    break;
                case 0x11f0: case 0x1489:
                    ok = Ov002_CountSpellsAndTraps(opponent) > 1;
                    break;
                }
                if (ok) {
                    data_ov002_022cf16c.selectionPlayer = player;
                    data_ov002_022cf16c.actionRunning = 1;
                    func_ov002_02259774(player, j, 0, 5);
                    return 1;
                }
            } else if (owner->slots[j].value) {
                int ok = 0;
                switch (id) {
                case 0x1005:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                }
                if (ok) {
                    data_ov002_022cf16c.selectionPlayer = player;
                    data_ov002_022cf16c.actionRunning = 1;
                    func_ov002_02259774(player, j, 0, 8);
                    return 1;
                }
            } else {
                int ok = 0;
                switch (id) {
                case 0x101e: case 0x1868:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                }
                if (ok) {
                    data_ov002_022cf16c.selectionPlayer = player;
                    data_ov002_022cf16c.actionRunning = 1;
                    func_ov002_02259774(player, j, 0, 9);
                    return 1;
                }
            }
        }
    }
    return 0;
}
