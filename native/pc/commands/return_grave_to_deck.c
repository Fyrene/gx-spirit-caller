#include "screen.h"
#include "game/ov002_duel.h"

struct Rec { unsigned int id:13; unsigned int flag13:1; unsigned int mid:8; unsigned int hi:8; };
typedef union { struct { u16 player:1; u16 kind:5; u16 index:8; u16 flag14:1; u16 flag15:1; } b; u16 raw; } Location;
typedef struct { u16 flags; char pad[0x80a]; int f80c; int f810; int f814; struct Rec card; } State;
extern State gOv002_CommandQueue;

extern Ov002CardWord gOv002_MovingCard;
extern int Card_IsFusion(int unused0);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
void Ov002_CommandReturnGraveToDeck(void) {
    Location source, dest;
    int player = (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0;
    if (gOv002_CommandQueue.f810 == 0) {
        if (gOv002_Duel.players[player & 1].graveCount != 0) {
            Ov002_CopyCardWord(&gOv002_MovingCard, Ov002_GetCardWord(player, 14, gOv002_Duel.players[player & 1].graveCount - 1));
            source.b.player = (u16)player;
            source.b.kind = 14;
            source.b.index = (u16)(gOv002_Duel.players[player & 1].graveCount - 1);
            source.b.flag15 = 0;
            source.b.flag14 = 1;
            dest.b.player = (u16)player;
            dest.b.kind = (u16)(Card_IsFusion(gOv002_CommandQueue.card.id) ? 12 : 13);
            dest.b.index = 0;
            dest.b.flag15 = 0;
            dest.b.flag14 = 0;
            Ov002_RemoveCardAt(player, 14, gOv002_Duel.players[player & 1].graveCount - 1);
            Ov002_PlaceCardAt(dest.b.player, dest.b.kind, dest.b.index, &gOv002_MovingCard);
            Ov002_StartScreenCommand(24, (u16)(gOv002_CommandQueue.card.hi * 2 + gOv002_CommandQueue.card.flag13), source.raw, dest.raw);
        } else {
            gOv002_CommandQueue.f80c = 0;
        }
    }
}
