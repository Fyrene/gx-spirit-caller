#include "game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short bit0:1;
    unsigned short rest:15;
    char pad4[4];
    unsigned short masks[2];
    unsigned short total;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_StartSendMonstersAndTotalLevels(Self *p) {
    int slot, bit;
    switch(gOv002_Chain.state) {
    case 0:
        p->masks[1] = 0;
        p->masks[0] = 0;
        p->total = 0;
        Ov002_ShowPrompt(p->bit0, 0x3a);
        gOv002_Chain.state++;
        /* fall through */
    case 1:
        Ov002_StartSlotSelection(p->bit0, p->f0, Ov002_EffectFitsUnmarkedSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
        if(Ov002_IsTargetPicked()) {
            slot = gOv002_Duel.selectedPlayer;
            bit = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            p->total += Ov002_GetSlotLevel(slot, bit);
            p->masks[slot] |= 1 << bit;
            if(Ov002_CountSlotsWhere(p, Ov002_EffectFitsUnmarkedSlot) == 0) {
                gOv002_Chain.state++;
                return 0;
            } else {
                gOv002_Chain.state--;
                return 0;
            }
        } else {
            if(p->total == 0) { gOv002_Chain.state = 0; return 0; }
            gOv002_Chain.state++;
            return 0;
        }
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->masks[0] | (p->masks[1] << 16));
        gOv002_Chain.state++;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSendMonstersAndTotalLevels)
