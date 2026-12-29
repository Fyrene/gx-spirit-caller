/* Draw phase from src/overlay002/Ov002_RunDrawPhase.c, including the
 * original command order, two-player effect checks and event retry. */
#include "duel_commands.h"

int pc_draw_phase(Ov002Duel *duel, const int controllers[2], int *pending)
{
    int player = duel->turnPlayer;
    u32 flags = duel->players[player & 1].slots[11].flags;
    int special = (flags >> 24) & 1;
    int blocked;
    int j;
    Ov002Player *base;
    u32 sign;
    if ((flags & 1) || special) blocked=1; else blocked=0;
    switch (duel->stepState) {
    case 0:
        j = blocked | Ov002_SlotHasEffect(player,11,0x14ff);
        if (j | Ov002_SlotHasEffect(player,11,0x1548)) {
            if (controllers[player] == 1 && Ov002_IsLockedByYataGarasu(player))
                Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x23),5,0,0);
            else if (special)
                Ov002_ShowPrompt(player,0x132);
            else
                Ov002_ShowPrompt(player,0x133);
            Ov002_QueueSetPlayerFlag(player,0,0);
            return 1;
        }
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0xc),0,0,0);
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x28),13,0,0);
        duel->stepState++;
        return 0;
    case 1: {
        int other, j, i;
        if (duel->players[player & 1].handCount == 0 && Ov002_CountActiveCardsOf(player,0x1911,-1))
            Ov002_AddPlayerEffect(player,0x1911,1,0);
        for (i=0;i<2;i++) {
            other = player ^ (i == 0 ? 1 : 0);
            if (Ov002_SlotHasEffect(other,11,0x1504)) {
                Ov002_QueueShowCardEffect(1-other,0x1504);
                Ov002_BeginEventGroup();
                for (j=duel->players[other & 1].handCount-1;j>=0;j--)
                    Ov002_DiscardHandCard(other,j,1);
                Ov002_EndEventGroup();
            }
        }
        duel->stepState++;
        return 0;
    }
    case 2:
        j=Ov002_GetCurrentTurnEffectValue(player,11,0x14fd);
        if (j>=0) {
            Ov002_TryTriggerEffect((((u32)player << 31) & 0x80000000) | 0x025014fd,(u16)j,0);
            Ov002_QueueUpdateEffectNodeToClear(player,11,0x14fd,j);
            return 0;
        }
        if (Ov002_SlotHasCurrentTurnEffectValue(player,11,0x1885,0)) {
            Ov002_QueueShowCardEffect(1-player,0x1885);
            duel->stepState=7;
            return 0;
        }
        duel->stepState++;
        /* fall through */
    case 3: {
        int j;
        Ov002Slot *card, *card2;
        int i;
        if (duel->players[player & 1].deckCount) {
            base=&duel->players[player & 1];
            sign=((u32)player << 31) & 0x80000000;
            for(j=0,card=base->slots;j<=4;j++,card++) {
                if(Ov002_IsCardActiveAt(player,j,0x14c4))
                    Ov002_TryTriggerEffect(sign | 0x200000 | (((u32)j<<16)&0x1f0000) | 0x14c4,(u16)(card->card.index*2+card->card.player),0);
            }
            for(i=0,card2=base->slots;i<=4;i++,card2++) {
                if(Ov002_IsCardActiveAt(player,i,0x1a97))
                    Ov002_TryTriggerEffect(sign | 0x200000 | (((u32)i<<16)&0x1f0000) | 0x1a97,(u16)(card2->card.index*2+card2->card.player),0);
            }
            sign |= 0x004e1984;
            for (int k = base->graveCount - 1; k >= 0; --k) {
                const Ov002CardWord *card3 = &base->grave[k];
                if (card3->id == 0x1984)
                    Ov002_TryTriggerEffect(sign, (u16)(card3->index * 2 + card3->player), 0);
            }
        }
        duel->stepState++;
        return 0;
    }
    case 4:
        if(Ov002_SlotHasEffect(player,11,0x14c4)) duel->stepState+=3;
        else if(controllers[player]==1) duel->stepState+=2;
        else { Ov002_StartLocalSelection(1); duel->stepState++; }
        return 0;
    case 5:
        pc_draw_selection(duel);
        return 0;
    case 6:
        Ov002_QueueDrawCards(player,1,0);
        duel->stepState++;
        return 0;
    case 7:
        Ov002_RecordEvent(1,0);
        *pending=0;
        duel->stepState++;
        return 0;
    case 8:
        if(*pending) { duel->stepState--; return 0; }
        duel->stepState++;
        return 0;
    }
    return 1;
}
