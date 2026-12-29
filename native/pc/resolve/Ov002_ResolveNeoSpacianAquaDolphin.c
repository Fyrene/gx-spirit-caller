#include "game/ov002_duel.h"

typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern int Card_GetAttackOrUnknown(int unused0);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_CountMonstersInHand(int idx);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseOtherHandCard(int arg0, int arg1, int arg2);
int Ov002_ResolveNeoSpacianAquaDolphin(Card *p) {
    int i, slot, value;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (gOv002_Duel.players[(1-p->side)&1].handCount == 0) return 0;
        if (Ov002_CountMonstersInHand(1-p->side) == 0) {
            Ov002_QueueSetHandOpen(1-p->side, 1);
            return 0x6e;
        }
        Ov002_RequestChooseOtherHandCard(p->side, p->id, 1);
        return 0x7f;
    case 0x7f:
        slot = gOv002_Duel.replyValues[0];
        value = Card_GetAttackOrUnknown(gOv002_Duel.players[(1-p->side)&1].hand[slot].id);
        if (value != 0xffff) {
            for (i=0; i<=4; i++) {
                if (gOv002_Duel.players[p->side&1].slots[i].card.id != 0 && gOv002_Duel.players[p->side&1].slots[i].active != 0) {
                    if (Ov002_GetSlotAttack(p->side, i) >= value) {
                        Ov002_BeginEventGroup();
                        Ov002_DestroyHandCard(1-p->side, slot, &gOv002_Duel.players[(1-p->side)&1].hand[slot], 1);
                        Ov002_DealEffectDamage(p, 1-p->side, 0x1f4);
                        Ov002_EndEventGroup();
                        return 0;
                    }
                }
            }
        }
        Ov002_DealEffectDamage(p, p->side, 0x1f4);
        return 0;
    case 0x6e:
        Ov002_ShowPrompt(p->side, 0x11);
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1-p->side, 0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveNeoSpacianAquaDolphin)
