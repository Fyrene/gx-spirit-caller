#include "game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short pad : 5;
    unsigned short tag : 6;
    unsigned short top : 4;
    unsigned short rest[3];
    unsigned short result;
} Self;
typedef struct { char pad[0x5b4]; int state; } Global;
extern Global gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_StartSelectAndSendSlot(Self *p) {
    if (p->tag == 0x23) return 1;
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(p->bit, 0x3a);
        Ov002_StartSlotSelection(p->bit, p->id, Ov002_EffectFitsSlot);
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int slot = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            p->result = gOv002_Duel.players[slot & 1].slots[index].card.id;
            Ov002_SendSlotWithoutSourceId(p, slot, index);
            return 1;
        }
        gOv002_Chain.state--;
        return 0;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSelectAndSendSlot)
