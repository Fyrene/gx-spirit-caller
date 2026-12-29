#include "game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4; char gap[8]; u16 result; } Card;
struct Self;
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char gap[0x18]; int slot; };
extern struct State gOv002_Chain;
extern struct Context gOv002_Battle;
extern int gOv002_PlayerTypes[];

extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CanTargetSlot(Card *card, int side, int slot);
extern int Ov002_AskFromFourOptions(int,int,int,int,int,int);
extern void Ov002_ShowPrompt(int a,int b);
extern void Ov002_AddTarget(struct Self *self,int side,int slot);
extern int Ov002_AiPickEquipTarget(Card *,int,int,int);
extern int Ov002_EffectFitsSlot(void *a0,int a1,int a2);
extern void Ov002_StartSlotSelection(int arg0,int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_ChooseKunaiWithChain(Card *self) {
    int available, other, side, slot;
    switch (gOv002_Chain.state) {
    case 0:
        available = Ov002_CountFittingSlots(self) > 0;
        other = 0;
        if ((u16)(self->kind + 0xffee) <= 1) {
            side = gOv002_Battle.side;
            slot = gOv002_Battle.slot;
            if (gOv002_Duel.players[side & 1].slots[slot].card.id != 0 &&
                gOv002_Duel.players[side & 1].slots[slot].value == 0 &&
                Ov002_CanTargetSlot(self, side, slot) != 0) {
                if (self->side != side) other = 1;
            }
        }
        if (available && other) {
            if (gOv002_PlayerTypes[self->side] == 1) gOv002_Duel.dialogResult = 2;
            else Ov002_AskFromFourOptions(0x103, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
        } else if (other) gOv002_Duel.dialogResult = 0;
        else if (available) gOv002_Duel.dialogResult = 1;
        gOv002_Chain.state++;
        return 0;
    case 1:
        self->result = gOv002_Duel.dialogResult + 1;
        if (gOv002_Duel.dialogResult != 1)
            Ov002_AddTarget((struct Self *)self, gOv002_Battle.side, gOv002_Battle.slot);
        if (gOv002_Duel.dialogResult == 0) return 1;
        gOv002_Chain.state++;
        return 0;
    case 2:
        if (gOv002_PlayerTypes[self->side] == 1) {
            slot = Ov002_AiPickEquipTarget(self,self->side,-1,1);
            Ov002_AddTarget((struct Self *)self,self->side,slot);
            return 1;
        }
        Ov002_ShowPrompt(self->side,0x79);
        Ov002_StartSlotSelection(self->side,self->id,Ov002_EffectFitsSlot);
        gOv002_Chain.state++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget((struct Self *)self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.state--;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseKunaiWithChain)
