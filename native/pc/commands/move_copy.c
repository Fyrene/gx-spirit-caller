#include "screen.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 player:1; u16 kind:5; u16 index:10; } Input;
typedef struct Rec { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a; Input src,dst; u16 flags; char pad[0x804]; int active,state; int unused; Card card; } State;
extern State gOv002_CommandQueue;
extern char gOv002_Duel_GraveCount[],gOv002_Duel_RemovedCounts[],gOv002_HandCounts[];
extern Card gOv002_MovingCard;
extern int gOv002_DuelInfo[];
extern int Card_IsMonster(int x);
/* Existing definition types self as void *, but this caller passes integer IDs. */
extern void Ov002_AddToDuelRecord(int self,int arg1);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern u32 Ov002_FindCard(int id);
extern int Ov002_FindInGrave(int player,int id);
extern int Ov002_FindInRemoved(u32 a,u32 b);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_PlaceCardAt(int arg0,int kind,int v,struct Rec *p);
extern void Ov002_AddToActiveCardCounters(int player,int arg1,int arg2);
extern void Ov002_SetActiveCardFlag5(int player,int arg);
extern void Ov002_MoveGraveCopyToEnd(int player,u16 id);
extern void Ov002_MoveRemovedCopyToEnd(int player,u16 id);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetBattlePositionAt(int player,int kind,int extra);
extern int Ov002_IsCardVisible(int player,int kind,int extra);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandMoveCopy(void) {
    Input src = gOv002_CommandQueue.src;
    int player = src.player;
    int kind = src.kind;
    int id = src.index;
    u32 found = Ov002_FindCard(id);
    Input dst = gOv002_CommandQueue.dst;
    int index = (u16)(found >> 16);
    int dp = dst.player;
    int dk = dst.kind;
    int di = dst.index;
    u16 flags = gOv002_CommandQueue.flags;
    Loc from, to;
    Card *card;
    switch(gOv002_CommandQueue.state) {
    case 0:
        if(kind == 14) {
            if(*(u32 *)(gOv002_Duel_GraveCount + (player & 1)*0x868)-1 != (unsigned)Ov002_FindInGrave(player,id)) {
                Ov002_MoveGraveCopyToEnd(player,(u16)id);
                Ov002_StartScreenCommand(0x16,player,kind,id);
            }
        }
        if(kind == 15) {
            if(*(u32 *)(gOv002_Duel_RemovedCounts + (player & 1)*0x868)-1 != (unsigned)Ov002_FindInRemoved(player,id)) {
                Ov002_MoveRemovedCopyToEnd(player,(u16)id);
                Ov002_StartScreenCommand(0x16,player,kind,id);
            }
        }
        gOv002_CommandQueue.state++;
        break;
    case 1:
        if(Ov002_IsScreenCommandBusy(0x16)) return;
        if((found & 0xff) != (unsigned)player || (((u16)found >> 8)&0xff) != kind) {
            gOv002_CommandQueue.active = 0;
            return;
        }
        card = Ov002_GetCardWord(player,kind,index);
        card->b18 = (flags & 1) ? 1:0;
        card->b19 = 0;
        card->b17 = 0;
        card->b20 = 0;
        if(kind == 11) card->mode = (((flags & 0x20)?1:0)<<1) | ((flags & 0x10)?1:0);
        switch(dk) { case 11: case 12: case 13:
            card->b14 = 0;
            card->mode = 0;
            card->b21 = 0; break;
        }
        if(dk == 14 && kind != 15) {
            Ov002_AddToActiveCardCounters(0,0x1361,1 << (card->flag13 << 3));
            Ov002_AddToActiveCardCounters(1,0x1361,1 << (card->flag13 << 3));
            if(Card_IsMonster(card->id)) Ov002_SetActiveCardFlag5(1-card->flag13,0x1574);
        }
        Ov002_CopyCardWord((int *)&gOv002_MovingCard,(const int *)card);
        if(dk == 11) di = *(int *)(gOv002_HandCounts + (dp & 1)*0x868);
        if(player == (gOv002_DuelInfo[1]^1) && (flags & 1)) {
            if(dk == 15) {
                Ov002_AddToDuelRecord(0x26,1);
                if(Card_IsMonster(gOv002_CommandQueue.card.id) && !(flags & 0x80)) Ov002_AddToDuelRecord(0x27,1);
            }
            if(kind == 11) Ov002_AddToDuelRecord(0x28,1);
        }
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.index = (u16)index;
        from.b15 = (u16)Ov002_GetBattlePositionAt(from.player,from.kind,from.index);
        from.b14 = (u16)Ov002_IsCardVisible(from.player,from.kind,from.index);
        to.player = (u16)dp;
        to.kind = (u16)dk;
        to.index = (u16)di;
        Ov002_RemoveCardAt(from.player,from.kind,index);
        {
            int v = dk == 15 ? 0 : to.index;
            if(flags & 0x80) v = 0x80;
            Ov002_PlaceCardAt(to.player,to.kind,v,&gOv002_MovingCard);
        }
        to.b15 = (u16)Ov002_GetBattlePositionAt(to.player,to.kind,to.index);
        to.b14 = (u16)Ov002_IsCardVisible(to.player,to.kind,to.index);
        Ov002_StartScreenCommand(0x18,(u16)(gOv002_CommandQueue.card.hi*2+gOv002_CommandQueue.card.flag13),*(u16 *)&from,*(u16 *)&to);
        gOv002_CommandQueue.state++;
        break;
    case 2:
        if(Ov002_IsScreenCommandBusy(-1)) return;
        gOv002_CommandQueue.active = 0;
        return;
    }
}
