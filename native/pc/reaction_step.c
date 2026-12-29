/* 022465d4. Keep the status reads and effect checks in dispatch order. */
#include "reaction_step.h"
#include "outcome.h"
#include "duel_commands.h"
#include <stdio.h>
#include <stdlib.h>

extern int Ov002_HasEventReply(int player, int filter);
extern int Card_IsMonster(int id);
extern void Ov002_SendLinkMessage(int code, int index, void *data, int size);

static _Noreturn void missing(const char *operation)
{
    fprintf(stderr, "Unbound reaction %s\n", operation);
    abort();
}

static void activate(Ov002Duel *duel, const PcReactionActions *actions)
{
    switch (duel->selectedArea) {
    case 11:
        if (Card_IsMonster(duel->selectedId)) {
            if (!actions->use_monster) missing("022582b4");
            actions->use_monster(0);
        } else {
            if (!actions->use_spell) missing("022583b4");
            actions->use_spell(1, 0, NULL);
        }
        break;
    case 12: case 13: case 14: case 15:
        if (!actions->use_pile) missing("02258500");
        actions->use_pile(0, duel->selectedPlayer, duel->selectedArea);
        break;
    default:
        if (!actions->use_slot) missing("02258168");
        actions->use_slot(0);
        break;
    }
}

int pc_reaction_step(PcReactions *q, int local, int battle, int panel,
                     const int controllers[2], unsigned char *link_flags,
                     const PcReactionActions *actions)
{
    Ov002Duel *duel = &gOv002_Duel;
    int player = q->player;
    switch (q->step) {
    case 0:
        if (Ov002_DecideDuelWinner()) {
            q->running = 0;
            return 1;
        }
        q->result = 0;
        ++q->step;
        /* fall through */
    case 1: case 5:
        if (q->kind[0] >= 31 && q->kind[0] <= 33 && !Ov002_HasEventReply(player, 0)) {
            q->step = 50;
            return 1;
        }
        if (controllers[player] == 1) {
            int choice = 0;
            if (Ov002_HasEventReply(player, 1)) {
                if (!actions->ai_choice) missing("0228c1d0");
                choice = actions->ai_choice(player, NULL);
            }
            q->step = choice ? 11 : 50;
        } else if (controllers[player] == 2) {
            q->step = 20;
        } else {
            char text[REACTION_TEXT_SIZE];
            int available = Ov002_HasEventReply(player, 0);
            if (!pc_reaction_prompt(text, q, local, duel->turnPlayer, battle, available))
                missing("oversized prompt");
            int mode = available ? Ov002_HasEventReply(player, 1) + 1 : 0;
            if (q->step == 5) mode = 3;
            if (pc_offer_message(panel, mode)) {
                if (!actions->open_message) missing("021ae4a0 / 0229f9a4");
                actions->open_message(text, mode);
            } else {
                duel->dialogResult = 0;
            }
            q->step = 2;
        }
        return 1;
    case 2:
        if (!duel->dialogResult) {
            q->step = 50;
        } else {
            q->step = 10;
            duel->selectionDone = 0;
        }
        return 1;
    case 10:
        Ov002_StartLocalSelection(4);
        ++q->step;
        return 1;
    case 11:
        if (!duel->selectionDone) {
            q->step = 5;
        } else if (duel->selectedAction == 3) {
            q->step = 30;
        } else {
            if (duel->selectedAction == 1) {
                if (!actions->open_list) missing("Ov002_OpenCardList");
                actions->open_list(duel->selectedPlayer, (int)duel->selectedArea - 11,
                                   -1, duel->selectedArea);
            }
            --q->step;
        }
        return 1;
    case 20:
        if (duel->linked) {
            u16 words[1 + 3 * REACTION_LIMIT];
            unsigned count = pc_reaction_payload(q, words);
            Ov002_SendLinkMessage(12, -1, words, (int)(count * sizeof *words));
        }
        q->result = 0;
        *link_flags &= ~(1u << 5);
        ++q->step;
        return 1;
    case 21:
        if (*link_flags & (1u << 5))
            q->step = q->result ? 30 : 50;
        return 1;
    case 30:
        activate(duel, actions);
        if (!duel->selectionDone) {
            q->result = 1;
            q->running = 0;
        }
        return 1;
    case 50:
        pc_next_responder(q, duel->turnPlayer);
        return 1;
    }
    return 1;
}
