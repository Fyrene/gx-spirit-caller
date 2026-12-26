/* 02246a50. The link peer has its own reply state, separate from
   the local chain prompt and from the reaction queue's turn. */
#include "reply.h"
#include "list_owner.h"
#include "commands/screen.h"
#include <stdlib.h>
extern int data_ov002_022cd73c[], data_ov002_022cd744[], gOv002_Battle;
int func_ov002_02245dd4(int, int);
int func_ov002_02245f18(PcTrigger *, int, int);
void func_ov002_021b1458(int, int, int, int);
_Static_assert(offsetof(LegacyEvents, reply_step) == 0x694 &&
                   offsetof(LegacyEvents, reply_chain) == 0x698,
               "EUR link prompt");
int func_ov002_02246a50(void) {
    LegacyEvents *e = &data_ov002_022ce288;
    Ov002Duel *d = &data_ov002_022cf16c;
    int player = data_ov002_022cd73c[1];
    PcTrigger *card = NULL;
    if (e->reply_chain) {
        if (e->depth < 1 || e->depth > 16)
            abort();
        card = &e->entries[32 + e->depth - 1];
    }
    switch (e->reply_step) {
    case 0:
        if (data_ov002_022cd744[player] == 1) {
            if (card ? func_ov002_02245f18(card, player, 1) && func_ov002_0228c330(player, card)
                     : func_ov002_02245dd4(player, 1) && func_ov002_0228c1d0(player, NULL)) {
                e->reply_step = 4;
                return 0;
            }
            func_ov002_021b1458(0x10, 0, 0, 0);
            return 1;
        }
        e->reply_step++;
        /* fall through */
    case 1:
    case 5: {
        char text[REACTION_TEXT_SIZE];
        int available = card ? func_ov002_02245f18(card, player, 0) : func_ov002_02245dd4(player, 0);
        if (card)
            pc_chain_prompt(text, card, available);
        else if (!pc_reaction_prompt(text, &e->reactions, player, d->turnPlayer, gOv002_Battle,
                                     available))
            abort();
        int mode = available ? 1 + (card ? func_ov002_02245f18(card, player, 1)
                                         : func_ov002_02245dd4(player, 1))
                             : 0;
        pc_show_prompt_text(2, text, e->reply_step == 5 ? 3 : mode);
        e->reply_step = 2;
        return 0;
    }
    default:
        return pc_continue_reply(e, d);
    }
}
