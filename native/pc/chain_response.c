/* EUR 021e3968. The response state shares the reaction queue's reserved
 * word. The chain card is a pointer throughout the action, including AI. */
#include "chain.h"
#include "duel_commands.h"
#include "card_action.h"
#include "reaction_step.h"
#include "../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int Card_IsMonster(int);
extern int Ov002_HasChainReply(PcTrigger *, int, int);
extern void Ov002_SendShortLinkMessage(int,int,int,int);
extern void Ov002_PlaceSelectedSpellOrTrap(int,int,void *);

static _Noreturn void missing(const char *method)
{
    fprintf(stderr,"Unbound chain response %s\n",method);
    abort();
}

void pc_chain_prompt(char text[REACTION_TEXT_SIZE], PcTrigger *card, int available)
{
    int length;
    if (!available) {
        /* EUR separator at 022ca9b8. */
        length = snprintf(text,REACTION_TEXT_SIZE,"%s\n%s",DialogText_Get(0xcd),DialogText_Get(0xce));
    } else {
        const char *format = DialogText_Get(Card_IsMonster(card->id) ? 7 : 8);
        const char *token = strstr(format,"%s");
        if (token)
            length = snprintf(text,REACTION_TEXT_SIZE,"%.*s%s%s",(int)(token-format),format,
                              Card_GetName(card->id),token+2);
        else length = snprintf(text,REACTION_TEXT_SIZE,"%s",format);
    }
    if ((unsigned)length >= REACTION_TEXT_SIZE) missing("oversize text");
}

int pc_chain_response(PcTrigger *card, int side, LegacyEvents *events, const int controllers[2],
                      int preference, u32 *flags, int (*choose)(int, PcTrigger *),
                      void (*show)(const char *, int))
{
    Ov002Duel *d = &gOv002_Duel;
    PcReactions *q = &events->reactions;
    int *state = &q->reserved;
    switch (*state) {
    case 0:
        ++*state;
        /* fall through */
    case 1: case 5:
        if (controllers[side] == 1) {
            if (Ov002_HasChainReply(card,side,1)) {
                if (!choose) missing("0228c330");
                if (choose(side,card)) {
                    *state = 11;
                    return 0;
                }
            }
            return 1;
        }
        if (controllers[side] == 2) {
            *state = 20;
        } else {
            char text[REACTION_TEXT_SIZE];
            int available = Ov002_HasChainReply(card,side,0);
            pc_chain_prompt(text,card,available);
            int mode = available ? Ov002_HasChainReply(card,side,1)+1 : 0;
            if (*state == 5) mode = 3;
            if (pc_offer_message(preference,mode)) {
                if (!show) missing("021ae4a0");
                show(text,mode);
            } else d->dialogResult = 0;
            *state = 2;
        }
        return 0;
    case 2:
        if (!d->dialogResult) return 1;
        *state = 10;
        d->selectionDone = 0;
        return 0;
    case 10:
        Ov002_StartLocalSelection(5);
        ++*state;
        return 0;
    case 11:
        if (!d->selectionDone) *state = 5;
        else if (d->selectedAction != 3) {
            d->actionRunning = 1;
            --*state;
        } else *state = 30;
        return 0;
    case 20:
        Ov002_SendShortLinkMessage(15,(u16)events->secondary_count,0,0);
        q->result = 0;
        *flags &= ~32u;
        ++*state;
        return 0;
    case 21:
        if (!(*flags & 32)) return 0;
        if (!q->result) return 1;
        *state = 30;
        return 0;
    case 30:
        Ov002_QueueCommand((side ? 0x8000 : 0)|0x62,side!=(card->side^card->flag14),0,0);
        ++*state;
        /* fall through */
    case 31:
        switch (d->selectedArea) {
        case 11:
            if (Card_IsMonster(d->selectedId)) pc_hand_effect(d,&q->blocked,card);
            else Ov002_PlaceSelectedSpellOrTrap(1,1,card);
            break;
        case 12: case 13: case 14: case 15: break;
        default: pc_field_effect(card); break;
        }
        if (d->selectionDone) return 0;
        q->running = 0;
        q->result = 1;
        return 1;
    default: return 1;
    }
}
