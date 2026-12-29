#include "card_list_storage.h"
#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue gOv002_CommandQueue;
void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_FindCard(int);
extern int Ov002_FindInGrave(int player, int id);
extern void Ov002_MoveGraveCopyToEnd(int, u16);
extern int Ov002_StartScreenCommand(int, int, int, int);
extern int Ov002_IsScreenCommandBusy(int arg);
static inline int pack(u16 hi, u16 lo) { return lo | ((u32)hi << 16); }
void Ov002_CommandRecordFusionMaterial(void) {
    int flag = (gOv002_CommandQueue.current.number & 0x8000) ? 1 : 0;
    int state = gOv002_CommandQueue.next;
    int type = gOv002_CommandQueue.current.kind;
    int slot = gOv002_CommandQueue.current.id;
    int id = gOv002_CommandQueue.current.flags;
    switch (state) {
    case 0: {
        Ov002CardWord *p = Ov002_GetCardWordByCopy(id);
        if (p)
            gOv002_CardListCards[slot] = *p;
        else {
            Ov002CardWord v = {0};
            v.id = gOv002_Duel.records[id].id;
            v.player = id;
            v.index = id >> 1;
            gOv002_CardListCards[slot] = v;
        }
    }
        if (type == 0x10) {
            int pos = ((int)(u16)Ov002_FindCard(id) >> 8) & 0xff;
            if ((unsigned int)(pos - 0xe) <= 1) {
                Ov002CardWord *p = Ov002_GetCardWordByCopy(id);
                p->unk15 = 1;
            }
            gOv002_CommandQueue.active = 0;
            return;
        }
        gOv002_CommandQueue.next++;
        if (type == 0xe) {

            if ((int)gOv002_Duel.players[flag & 1].graveCount - 1 !=
                Ov002_FindInGrave(flag, id)) {
                Ov002_MoveGraveCopyToEnd(flag, (u16)id);
                Ov002_StartScreenCommand(0x16, flag, type, id);
                return;
            }
        }
    /* fall through */
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0)
            return;
        Ov002_StartScreenCommand(0x2d, flag, type, pack(slot, id));
        gOv002_CommandQueue.next++;
        return;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2d) == 0)
            gOv002_CommandQueue.active = 0;
        break;
    }
}
