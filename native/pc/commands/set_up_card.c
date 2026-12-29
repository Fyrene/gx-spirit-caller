#include "screen.h"
#include "game/ov002_duel.h"

typedef Ov002CardWord Slot;
typedef struct { unsigned short player:1; unsigned short kind:5; unsigned short extra:8; unsigned short a:1; unsigned short b:1; } Packed;
typedef struct { unsigned short f0,f2,f4,f6; char pad[0x804]; int state; } State;
extern State gOv002_CommandQueue;

extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_GetPileCount(int player,int type);
extern int Ov002_TakeNextCardIndex(int bit0);
extern void Ov002_InitMonsterSlot(int,int,Slot *,int,int);
extern void Ov002_InitSpellOrTrapSlot(int,int,Slot *,int);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetRawCardIdAt(int player,int kind,int extra);
void Ov002_CommandSetUpCard(void) {
    int player,kind,extra,id,flags,index;
    Packed packed;

    Slot *p;
    player = (gOv002_CommandQueue.f0 & 0x8000) ? 1:0;
    kind = gOv002_CommandQueue.f2 & 0xff;
    extra = (gOv002_CommandQueue.f2 >> 8) & 0xff;
    flags = gOv002_CommandQueue.f6;
    id = gOv002_CommandQueue.f4;
    if (kind + extra <= 10) { kind += extra; extra = 0; }
    packed.player = (unsigned short)player;
    packed.kind = (unsigned short)kind;
    packed.extra = (unsigned short)extra;
    packed.a = (unsigned short)(flags % 10);
    packed.b = (unsigned short)(flags / 10);
    if ((kind >= 12 ? Ov002_GetPileCount(player,kind) : Ov002_GetRawCardIdAt(player,kind,extra)) != 0) {
        ((Slot *)Ov002_GetCardWord(player,kind,extra))->id = id;
        p = Ov002_GetCardWord(player,kind,extra);
        index = ((Slot *)Ov002_GetCardWord(player,kind,extra))->index * 2 + p->player;
        gOv002_Duel.records[index].id = (unsigned short)id;
    } else {
        Slot slot = {0};
        slot.id = id;
        slot.player = player;
        slot.marked = Card_IsSpecialSummonOnly(id);
        slot.index = Ov002_TakeNextCardIndex(player);
        index = slot.index * 2 + slot.player;
        gOv002_Duel.records[index].id = (unsigned short)id;
        if (kind < 5) {
            Ov002_InitMonsterSlot(player,kind,&slot,packed.b,packed.a);
            gOv002_Duel.players[player & 1].slots[kind].flags &= ~0x200000;
            if (Card_IsSpecialSummonOnly(id)) gOv002_Duel.players[player & 1].slots[kind].flags |= 0x10;
        } else if (kind <= 10) {
            Ov002_InitSpellOrTrapSlot(player,kind,&slot,packed.a);
            gOv002_Duel.players[player & 1].slots[kind].flags &= ~0x100000;
        } else {
            slot.marked = 0;
            switch(kind) {
            case 12: Ov002_AddToExtraDeck(player,&slot); break;
            case 13: Ov002_PutOnTopOfDeck(player,&slot); break;
            case 14: Ov002_AddToGrave(&slot); break;
            case 15: Ov002_AddToRemoved(&slot,0); break;
            }
        }
    }
    Ov002_StartScreenCommand(0x1b,*(unsigned short *)&packed,id,index);
    gOv002_CommandQueue.state = 0;
}
