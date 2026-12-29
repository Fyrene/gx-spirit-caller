#include "game/ov002_duel.h"

typedef struct { u16 value; u16 player:1; u16 rest:15; } Arg;
extern u32 gOv002_Chain[];

extern int gOv002_Battle[];
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
#include "dialog_text.h"
extern void pc_request_name(int, const char *);
extern int Ov002_ReturnSlotToHand(void *, int, int);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern int Ov002_GetEffectOptionMessage(int, int);
extern void Ov002_RequestRandomHandChoice(int arg0, int arg1);
extern void Ov002_RequestCardPromptWithValue(int arg0, int arg1, int arg2);
int Ov002_ResolveOrdealOfATraveler(Arg *p) {
    switch(gOv002_Chain[0x16a]) {
    case 0x80:
        if (gOv002_Duel.players[p->player & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(p->player, 0);
        return 0x7f;
    case 0x7f:
        gOv002_Chain[0x16b] = gOv002_Duel.replyValues[0];
        Ov002_RequestCardPromptWithValue(1-p->player, p->value, gOv002_Duel.replyValues[0]);
        return 0x7e;
    case 0x7e:
        pc_request_name(p->player, DialogText_Get(Ov002_GetEffectOptionMessage(p->value, gOv002_Duel.replyValues[0])));
        return 0x7d;
    case 0x7d: {
        int id, ok;
        Ov002_QueueShowHandCard(p->player, gOv002_Duel.players[p->player & 1].hand[gOv002_Chain[0x16b]].index * 2 + gOv002_Duel.players[p->player & 1].hand[gOv002_Chain[0x16b]].player);
        id = gOv002_Duel.players[p->player & 1].hand[gOv002_Chain[0x16b]].id;
        ok = 0;
        switch(gOv002_Duel.replyValues[0]) {
        case 0: ok = Card_IsMonster(id); break;
        case 1: ok = Card_GetType(id) == 0x16; break;
        case 2: ok = Card_GetType(id) == 0x17; break;
        }
        if (!ok) Ov002_ReturnSlotToHand(p, gOv002_Battle[0], gOv002_Battle[7]);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveOrdealOfATraveler)
