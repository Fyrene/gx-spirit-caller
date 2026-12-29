#include "request/request.h"

typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Input { u16 id; u16 side:1; u16 rest:15; u16 pad; u16 count:8; u16 rest2:8; };
#include "list_owner.h"
extern int gOv002_PlayerTypes[];

extern int Card_IsAmazoness(int);
extern void Ov002_ShowPrompt(int,int);
extern int Ov002_GetSlotCardId(int,int);
extern u32 Ov002_ReturnSlotsToHand(void *, u32);
extern void Ov002_QueueSetHandOpen(int,int);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *,int);
extern int Ov002_GetOwnListableHandAction(int,int,int);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_CountListableCards(int,int,int);
extern void Ov002_StartKind7LocalSelection(int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCardPrompt(int,int);
extern void Ov002_StartSpecialSummonAskPosition(int,void *,int,int);
int Ov002_ResolveDramaticRescue(struct Input *self, struct node *node) {
    int i, mask, side, slot, v;
    switch (gOv002_Chain.result) {
    case 0x80:
        mask=0;
        for(i=0;i<((struct Input *)node)->count;i++) {
            v=Ov002_GetTargetSlot(node,i);
            slot=(u8)((u16)v>>8);
            if((u32)slot<=4) {
                side=(u8)v;
                if(gOv002_Duel.players[side&1].slots[slot].active!=0) {
                    if(Card_IsAmazoness(Ov002_GetSlotCardId(side,slot))!=0)
                        mask|=1<<(slot+(side<<4));
                }
            }
        }
        mask=Ov002_ReturnSlotsToHand(self,mask);
        if(mask==0) return 0;
        LegacyEvents *events = &gOv002_Chain;
        unsigned head = events->list_start & 127;
        events->list_ring[head] = 0;
        for(side=0;side<2;side++) {
            int slot;
            for(slot=0;slot<=4;slot++) {
                if(mask & (1<<(slot+(side<<4)))) {
                    Ov002CardWord *s = &gOv002_Duel.players[side&1].slots[slot].card;
                    events->list_ring[head]++;
                    events->list_ring[(head + events->list_ring[head]) & 127] =
                        s->player + (s->index << 1);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        if(Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self,node != 0)==0) return 0;
        side=self->side;
        i=0;
        if((u32)i<gOv002_Duel.players[side&1].handCount) do {
            if(Ov002_CountListableCards(side,self->id,i)!=0) {
                Ov002_ShowPrompt(self->side,0x11e);
                return 0x7e;
            }
            side=self->side;
            i++;
        } while((u32)i<gOv002_Duel.players[side&1].handCount);
        Ov002_ShowPrompt(side,0x122);
        return 0x78;
    case 0x7e:
        side=self->side;
        if(gOv002_PlayerTypes[side]==1) Ov002_AiPickTarget(side,self->id,Ov002_GetOwnListableHandAction);
        else Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        return 0x7d;
    case 0x7d:
        if(Ov002_IsTargetPicked()==0) return 0x7f;
        side=self->side;
        Ov002_StartSpecialSummonAskPosition(side,(&gOv002_Duel.players[side&1].hand[gOv002_Duel.selectedIndex]),1,self->id<<16);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(self->side,1);
        Ov002_RequestCardPrompt(1-self->side,self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(self->side,0);
        return 0;
    default:return 0;
    }
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveDramaticRescue, 1)
