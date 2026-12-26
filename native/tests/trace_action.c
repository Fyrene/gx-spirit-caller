#include "../../include/game/ov002_duel.h"
#include "../pc/board_message.h"
#include "../pc/life_hud.h"
extern PcLifeHud data_ov002_022d1af8;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Observe the same words as the EUR recording without embedding the
 * original offsets in the input driver. */
void trace_hand_action(unsigned tick, const void *queue, const BoardMessage *msg,
                       int resolving, int scripts)
{
    const Ov002Duel *d = &data_ov002_022cf16c;
    const Ov002Player *player = &d->players[0];
    if (tick >= 44638) {
        unsigned head[2], state[3];
        memcpy(head,queue,sizeof head);
        memcpy(state,(const char *)queue+257*sizeof head,sizeof state);
        printf("place %u %u %u %u %u %u %u %d %d %d\n",tick,head[0],head[1],
               state[0],state[1],state[2],player->handCount,msg->mode,msg->step,msg->timer);
        if (resolving && tick >= 44648) {
            const PcLifeHud *hud = &data_ov002_022d1af8;
            printf("life %u %d %d %d %d %d %d %u %u\n",tick,d->players[0].lifePoints,d->players[1].lifePoints,
                   hud->life[0],hud->life[1],hud->scale,hud->delay,
                   d->players[0].graveCount,d->players[1].graveCount);
            if ((unsigned)d->actionSlot >= 12) abort();
            const Ov002Slot *slot = &player->slots[d->actionSlot];
            printf("resolve %u %d %d %d %d %d %d %u %d %d %u %u %u %u\n",
                   tick,d->stepState,d->selectionKind,d->selectionActive,d->selectionDone,
                   d->actionRunning,d->actionSlot,state[1],msg->mode,scripts,
                   (unsigned)slot->card.id,(unsigned)slot->card.index*2+slot->card.player,
                   (unsigned)slot->active,player->handCount);
        }
    }
    printf("hand action %u %d %d %d %d %d %d %d %u %d %d\n",tick,d->turnStep,
           d->selectionCard,d->selectedId,d->selectedCopy,d->selectedAction,
           d->actionState,d->selectedPlayer,d->selectedArea,d->selectedIndex,d->unk1d80);
    fflush(stdout);
}
