#include "game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4, unk6;
    unsigned short bits, count;
    unsigned short masks[2];
} Entry;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern unsigned int Ov002_GetSlotAttributeMask(unsigned int a, unsigned int b);
extern unsigned int Ov002_CountSetBits(unsigned int x);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_IsUnselectedStatTribute(void *a, int b, int c);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_StartElementalBurst(Entry *p) {
    int side, index;
    unsigned int bits;
    Ov002Slot *slot;
    switch (gOv002_Chain.state) {
    case 0:
        p->bits = 0;
        p->count = 0;
        p->masks[1] = 0;
        p->masks[0] = 0;
        Ov002_ShowPrompt(p->side, 0x12);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(p->side, p->id, Ov002_IsUnselectedStatTribute);
        gOv002_Chain.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            side = gOv002_Duel.selectedPlayer;
            index = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            bits = Ov002_GetSlotAttributeMask(side, index);
            (&p->bits)[side + 2] |= 1 << index;
            slot = gOv002_Duel.players[side & 1].slots;
            Ov002_StartScreenCommand(0x28, side, index, slot[index].card.index * 2 + slot[index].card.player);
            if ((int)Ov002_CountSetBits(bits) > 1) p->count++;
            else p->bits |= bits;
            if ((int)(p->count + Ov002_CountSetBits(p->bits)) >= 4) {
                Ov002_TributeOwnSlots(p->side, p->masks[0] | (p->masks[1] << 16));
                return 1;
            }
            gOv002_Chain.state--;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Chain.state = 0;
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartElementalBurst)
