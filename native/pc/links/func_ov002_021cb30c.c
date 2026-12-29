#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue gOv002_CommandQueue;
void *Ov002_GetCardWordByCopy(int copy);
#include "state/departure.h"
_Static_assert(offsetof(Ov002Battle, sides[0].effectSuppression) == 0x60, "EUR 022cd454");
typedef struct {
    u16 player : 1;
    u16 kind : 5;
    u16 index : 8;
    u16 b14 : 1;
    u16 b15 : 1;
} Loc;
static u16 pack(Loc loc) {
    u16 word;
    _Static_assert(sizeof loc == sizeof word, "EUR card location");
    memcpy(&word, &loc, sizeof word);
    return word;
}
extern void Ov002_RemoveLinksFromSlot(int a0, int a1);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern void Ov002_ClearDuelBytes(void *dst, int size);
void Ov002_CommandSaveBattleSlot(void) {
    int player = (gOv002_CommandQueue.current.number & 0x8000) ? 1 : 0;
    int index = gOv002_CommandQueue.current.kind;
    int dest = gOv002_CommandQueue.current.id;
    Loc from, to;
    switch (gOv002_CommandQueue.next) {
    case 0:
        from.player = (u16)player;
        from.kind = 0;
        from.index = (u16)index;
        from.b15 = gOv002_Duel.players[player & 1].slots[index].value;
        from.b14 = gOv002_Duel.players[player & 1].slots[index].active;
        to.player = (u16)player;
        to.kind = (u16)index;
        to.index = 0xff;
        to.b15 = from.b15;
        to.b14 = from.b14;
        Ov002_StartScreenCommand(0x18,
                            (u16)(gOv002_Duel.players[player & 1].slots[index].card.index * 2 +
                                  gOv002_Duel.players[player & 1].slots[index].card.player) |
                                0x60000,
                            pack(from), pack(to));
        gOv002_CommandQueue.next++;
        break;
    case 1:
        Ov002_RemoveLinksFromSlot(player, index);
        Ov002_CopyDuelBytes(&gOv002_SavedBattleSlots[dest],
                            &gOv002_Duel.players[player & 1].slots[index], sizeof(Ov002Slot));
        gOv002_SavedBattleSlots[dest].card.used =
            gOv002_Battle.sides[gOv002_Battle.player ^ dest].effectSuppression > 0 ? 1 : 0;
        Ov002_ClearDuelBytes(&gOv002_Duel.players[player & 1].slots[index], sizeof(Ov002Slot));
        gOv002_Duel.leavingSlots &= ~(1 << (index + (player << 4)));
        gOv002_CommandQueue.active = 0;
        break;
    }
}
