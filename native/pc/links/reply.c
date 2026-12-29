/* 02246a50. The link peer has its own reply state, separate from
   the local chain prompt and from the reaction queue's turn. */
#include "reply.h"
#include "list_owner.h"
#include "commands/screen.h"
#include <stdlib.h>
extern int gOv002_DuelInfo[], gOv002_PlayerTypes[], gOv002_Battle;
int Ov002_HasEventReply(int, int);
int Ov002_HasChainReply(PcTrigger *, int, int);
void Ov002_SendShortLinkMessage(int, int, int, int);
_Static_assert(offsetof(LegacyEvents, reply_step) == 0x694 &&
                   offsetof(LegacyEvents, reply_chain) == 0x698,
               "EUR link prompt");
int Ov002_AnswerLinkReplyRequest(void) {
    LegacyEvents *e = &gOv002_Chain;
    Ov002Duel *d = &gOv002_Duel;
    int player = gOv002_DuelInfo[1];
    PcTrigger *card = NULL;
    if (e->reply_chain) {
        if (e->depth < 1 || e->depth > 16)
            abort();
        card = &e->entries[32 + e->depth - 1];
    }
    switch (e->reply_step) {
    case 0:
        if (gOv002_PlayerTypes[player] == 1) {
            if (card ? Ov002_HasChainReply(card, player, 1) && Ov002_AiChooseChainReply(player, card)
                     : Ov002_HasEventReply(player, 1) && Ov002_AiChooseEventReply(player, NULL)) {
                e->reply_step = 4;
                return 0;
            }
            Ov002_SendShortLinkMessage(0x10, 0, 0, 0);
            return 1;
        }
        e->reply_step++;
        /* fall through */
    case 1:
    case 5: {
        char text[REACTION_TEXT_SIZE];
        int available = card ? Ov002_HasChainReply(card, player, 0) : Ov002_HasEventReply(player, 0);
        if (card)
            pc_chain_prompt(text, card, available);
        else if (!pc_reaction_prompt(text, &e->reactions, player, d->turnPlayer, gOv002_Battle,
                                     available))
            abort();
        int mode = available ? 1 + (card ? Ov002_HasChainReply(card, player, 1)
                                         : Ov002_HasEventReply(player, 1))
                             : 0;
        pc_show_prompt_text(2, text, e->reply_step == 5 ? 3 : mode);
        e->reply_step = 2;
        return 0;
    }
    default:
        return pc_continue_reply(e, d);
    }
}
