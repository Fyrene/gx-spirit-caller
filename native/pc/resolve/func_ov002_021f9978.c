#include "game/ov002_duel.h"

struct F021f4a4c_Self {
    unsigned short pad0;
    struct { unsigned short bit0:1; unsigned short rest:15; } f2;
    int pad4;
    unsigned short masks[2];
    unsigned short count;
};
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *self, int unused1);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_StartChooseTributesAndMarkUse(struct F021f4a4c_Self *self, int arg) {
    int side, first, second;
    Ov002Player *player;
    Ov002CardWord *card;
    switch (gOv002_Chain.step) {
    case 0:
        self->masks[1]=0;
        self->masks[0]=0;
        self->count=0;
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_ShowPrompt(self->f2.bit0, 0x12);
        gOv002_Duel.dialogResult=1;
        gOv002_Chain.step++;
        return 0;
    case 2: case 5:
        if (gOv002_Duel.dialogResult == 0) {
            gOv002_Chain.step=7;
            return 0;
        }
        Ov002_StartSlotSelection(self->f2.bit0,1,Ov002_EffectFitsUnmarkedSlot);
        gOv002_Chain.step++;
        return 0;
    case 3: case 6:
        if (Ov002_IsTargetPicked()) {
            side=gOv002_Duel.selectedPlayer;
            first=gOv002_Duel.selectedArea;
            second=gOv002_Duel.selectedIndex;
            player=&gOv002_Duel.players[side & 1];
            self->masks[side] |= 1 << (first+second);
            card=&player->slots[first+second].card;
            Ov002_StartScreenCommand(0x28,side,first+second,card->index*2+card->player);
            self->count++;
            gOv002_Chain.step++;
            return 0;
        } else {
            gOv002_Chain.step-=2;
            return 0;
        }
    case 4:
        if (self->count >= Ov002_CountFittingSlots(self)) {
            gOv002_Chain.step=7;
            return 0;
        }
        if (gOv002_PlayerTypes[self->f2.bit0] == 1) {
            gOv002_Duel.dialogResult=0;
        } else {
            Ov002_AskYesNo(0x138);
        }
        gOv002_Chain.step++;
        return 0;
    case 7:
        Ov002_TributeOwnSlots(self->f2.bit0,self->masks[0] | self->masks[1]<<16);
        Ov002_StartMarkOncePerTurn(self,arg);
        return 1;
    }
    return 0;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartChooseTributesAndMarkUse)
