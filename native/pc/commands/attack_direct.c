#include "screen.h"
/* Ov002_CommandAttackDirectly. A player address was stored in a u32.
 * Use the same field and battle types as the monster attack command. */
#include "game/ov002_battle.h"
#include "../command_queue.h"

extern PcCommandQueue gOv002_CommandQueue;
extern int Ov002_GetSlotCardId(int,int);
extern void Ov002_SetPlayerFlag(int,int,int);
extern void Ov002_SetDuelFlag(int,int);
extern int Ov002_IsScreenCommandBusy(int);

void Ov002_CommandAttackDirectly(void)
{
    PcCommandQueue *q=&gOv002_CommandQueue;
    int player=(q->current.number & 0x8000)!=0;
    int slot=q->current.kind;
    if (q->next==0) {
        Ov002Slot *slots=gOv002_Duel.players[player].slots;
        Ov002CardWord card=slots[slot].card;
        gOv002_Battle.direct=1;
        gOv002_Battle.player=player;
        gOv002_Battle.other=1-player;
        gOv002_Battle.slot=slot;
        gOv002_Battle.otherSlot=5;
        gOv002_Battle.packed=card.index*2+card.player;
        gOv002_Battle.revealedId=0;
        for (int i=0;i<5;i++)
            if (i!=slot && Ov002_GetSlotCardId(player,i)==0x1a79)
                slots[i].counter=0;
        Ov002_SetPlayerFlag(player,0x12,1);
        Ov002_SetDuelFlag(1,1);
        Ov002_StartScreenCommand(11,slot,1-player,5);
        ++q->next;
    }
    if (!Ov002_IsScreenCommandBusy(11)) q->active=0;
}
