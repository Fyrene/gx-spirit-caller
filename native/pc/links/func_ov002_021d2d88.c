#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
void *Ov002_GetCardWordByCopy(int copy);
extern Ov002CardWord data_ov002_022cdc88[256];
extern int Ov002_FindCard(int);
extern int Ov002_FindInGrave(int player, int id);
extern void Ov002_MoveGraveCopyToEnd(int, u16);
extern int func_ov002_0229ade0(int, int, int, int);
extern int Ov002_IsScreenCommandBusy(int arg);
static inline int pack(u16 hi, u16 lo) { return lo | ((u32)hi << 16); }
void func_ov002_021d2d88(void) {
    int flag = (data_ov002_022ce950.current.number & 0x8000) ? 1 : 0;
    int state = data_ov002_022ce950.next;
    int type = data_ov002_022ce950.current.kind;
    int slot = data_ov002_022ce950.current.id;
    int id = data_ov002_022ce950.current.flags;
    switch (state) {
    case 0: {
        Ov002CardWord *p = Ov002_GetCardWordByCopy(id);
        if (p)
            data_ov002_022cdc88[slot] = *p;
        else {
            Ov002CardWord v = {0};
            v.id = data_ov002_022cf16c.records[id].id;
            v.player = id;
            v.index = id >> 1;
            data_ov002_022cdc88[slot] = v;
        }
    }
        if (type == 0x10) {
            int pos = ((int)(u16)Ov002_FindCard(id) >> 8) & 0xff;
            if ((unsigned int)(pos - 0xe) <= 1) {
                Ov002CardWord *p = Ov002_GetCardWordByCopy(id);
                p->unk15 = 1;
            }
            data_ov002_022ce950.active = 0;
            return;
        }
        data_ov002_022ce950.next++;
        if (type == 0xe) {

            if ((int)data_ov002_022cf16c.players[flag & 1].graveCount - 1 !=
                Ov002_FindInGrave(flag, id)) {
                Ov002_MoveGraveCopyToEnd(flag, (u16)id);
                func_ov002_0229ade0(0x16, flag, type, id);
                return;
            }
        }
    /* fall through */
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0)
            return;
        func_ov002_0229ade0(0x2d, flag, type, pack(slot, id));
        data_ov002_022ce950.next++;
        return;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2d) == 0)
            data_ov002_022ce950.active = 0;
        break;
    }
}
