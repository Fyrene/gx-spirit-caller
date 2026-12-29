#include "screen.h"
#include "game/ov002_duel.h"

typedef struct { u32 id:13, extra:1, b14:1, stance:2, b17:1, active:1, b19:1, b20:1, b21:1, value:8, tail:2; } Card;
struct Rec { unsigned int id:13, flag13:1, mid:8, hi:8; };
typedef struct { u16 side:1, kind:5, index:8, f14:1, f15:1; } Ref;
typedef struct { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810, f814; Card card; } Ctx;
extern Ctx gOv002_CommandQueue;
extern int gOv002_DuelInfo[];

extern Ov002CardWord gOv002_MovingCard;
extern int Card_IsMonster(int x);
extern void Ov002_AddToDuelRecord(int self, int arg1);
extern int Ov002_FindCard(int val);
extern int Ov002_FindInGrave(int player, int id);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2);
extern void Ov002_MoveGraveCopyToEnd(int player, int id);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern int Ov002_GetBattlePositionAt(int player, int kind, int extra);
extern int Ov002_IsCardVisible(int player, int kind, int extra);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandRemoveFromPlay(void) {
    int flags, active, side, index, stance, kind, id;
    side = (gOv002_CommandQueue.f0 & 0x8000) != 0;
    kind = gOv002_CommandQueue.f2 & 0xff;
    id = gOv002_CommandQueue.f6;

    Ref src, dst;
    Card *p;
    int v, packed;
    if (kind <= 10) index = (gOv002_CommandQueue.f2 >> 8) & 0xff;
    else index = (u16)((u32)Ov002_FindCard(id) >> 16);
    flags = gOv002_CommandQueue.f4;
    stance = (flags & 0x30) != 0;
    active = flags & 1;
    switch (gOv002_CommandQueue.f810) {
    case 0:
        if (kind == 14 && gOv002_Duel.players[side & 1].graveCount - 1 != (unsigned)Ov002_FindInGrave(side,id)) {
            Ov002_MoveGraveCopyToEnd(side,(u16)id);
            Ov002_StartScreenCommand(0x16,side,kind,id);
        }
        gOv002_CommandQueue.f810++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        p = Ov002_GetCardWord(side,kind,index);
        v = ((Card *)Ov002_GetCardWord(side,kind,index))->value * 2 + p->extra;
        if (v != 0) Ov002_StartScreenCommand(0x1f,side,(u16)((unsigned char)kind | ((unsigned char)index << 8)),v);
        else gOv002_CommandQueue.f80c = 0;
        gOv002_CommandQueue.f810++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x1f) != 0) return;
        p = Ov002_GetCardWord(side,kind,index);
        p->active = active;
        p->b19 = 0;
        p->b17 = 0;
        p->b20 = 0;
        if ((u32)stance <= p->stance) stance = p->stance;
        p->stance = stance;
        p->b21 = 0;
        Ov002_AddToActiveCardCounters(0,0x16da,1);
        Ov002_AddToActiveCardCounters(1,0x16da,1);
        Ov002_CopyCardWord(&gOv002_MovingCard,(const void *)p);
        if (side == (gOv002_DuelInfo[1] ^ 1) && active != 0) {
            Ov002_AddToDuelRecord(0x26,1);
            if (Card_IsMonster(gOv002_CommandQueue.card.id) != 0) Ov002_AddToDuelRecord(0x27,1);
        }
        src.side = (u16)side;
        src.kind = (u16)kind;
        src.index = (u16)index;
        src.f15 = (u16)Ov002_GetBattlePositionAt(side,kind,index);
        src.f14 = (u16)Ov002_IsCardVisible(side,kind,index);
        dst.side = (u16)gOv002_CommandQueue.card.extra;
        dst.kind = 15;
        dst.index = (u16)gOv002_Duel.players[dst.side & 1].removedCount;
        Ov002_RemoveCardAt(src.side,src.kind,index);
        v = 0;
        if (flags & 0x80) v = 0x80;
        if (flags & 0x2040) {
            int slot = (flags & 0x2000) ? 0xff : kind;
            packed = side | ((src.f15 << 2) | (src.f14 << 1));
            v = (u16)(0x40 | ((unsigned char)((packed & 15) | ((unsigned char)(slot & 15) << 4)) << 8));
        }
        Ov002_PlaceCardAt(dst.side,dst.kind,v,&gOv002_MovingCard);
        dst.f15 = (u16)Ov002_GetBattlePositionAt(dst.side,dst.kind,dst.index);
        dst.f14 = (u16)Ov002_IsCardVisible(dst.side,dst.kind,dst.index);
        Ov002_StartScreenCommand(0x18,(u16)(gOv002_CommandQueue.card.value * 2 + gOv002_CommandQueue.card.extra),*(u16 *)&src,*(u16 *)&dst);
        gOv002_CommandQueue.f810++;
        break;
    case 3:
        if (active != 0 && kind + index <= 10) Ov002_StartScreenCommand(0x4a,side,gOv002_CommandQueue.card.value * 2 + gOv002_CommandQueue.card.extra,0);
        gOv002_CommandQueue.f810++;
        break;
    case 4:
        if (Ov002_IsScreenCommandBusy(0x4a) == 0) gOv002_CommandQueue.f80c = 0;
        break;
    }
}
