#include "inbox.h"
#include "dispatch.h"
#include "commands/screen.h"
#include "game/ov002_selection.h"
#include <stdlib.h>
int Card_IsMonster(int id);
extern int gOv002_DuelInfo[];
void Ov002_ActivatePlayerRequest(void);
_Static_assert(sizeof(Ov002Selection) == 28 && sizeof(PcTrigger) == 24 &&
                   offsetof(Ov002Duel, replyValues) == 0x1db0 &&
                   offsetof(Ov002Duel, linkEnded) == 0x1d10,
               "EUR link records");

/* 0226ad24 receives a count of halfwords. */
static void latch_request(int player, int kind, const u16 *payload, unsigned count) {
    Ov002Duel *d = &gOv002_Duel;
    d->requestPlayer = player;
    d->requestKind = kind;
    if (count > 8)
        count = 8;
    Ov002_CopyDuelBytes(d->requestValues, payload, count * sizeof *payload);
    Ov002_ActivatePlayerRequest();
}
static PcTrigger *secondary(int index) {
    if ((unsigned)index >= 16)
        abort();
    return &gOv002_Chain.entries[32 + index];
}
extern void Ov002_SendShortLinkMessage(int, int, int, int);
extern void Ov002_AdjustLinkMessageBalance(int, int);
extern void Ov002_RecordSpellTrapActivation(PcTrigger *, int);
extern void Ov002_ReceiveCommand(u16, u16, u16, u16);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_BeginEventGroupKeepingEvents(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueuePackedEffect(int, u32, int, u32);
extern int Ov002_CanResolveLink(PcTrigger *);
extern void Ov002_RecordEvent(int, u32);
extern void Ov002_RecordSelectedAction(int, int, int, int);
extern void Ov002_BeginLinkedSummonPlacement(void);

int pc_receive_duel_packet(unsigned size, int (*begin)(void)) {
    PcDuelInbox *inbox = &gOv002_LinkBuffer;
    Ov002Duel *d = &gOv002_Duel;
    LegacyEvents *events = &gOv002_Chain;
    u16 *payload = inbox->payload, *src;
    int i, n;
    PcTrigger *rec;
    /* Size includes the command halfword. Reject a truncated copy
       before consuming the acknowledgement or changing either queue. */
    static const u8 minimum_words[32] = {
        [7] = 4,   [9] = 3,   [10] = 1,  [11] = 1,  [12] = 1,  [14] = 3,  [15] = 1,
        [17] = 3,  [18] = 13, [19] = 1,  [20] = 6,  [21] = 14, [22] = 14, [24] = 13,
        [26] = 13, [27] = 12, [28] = 13, [29] = 12, [30] = 9,  [31] = 8};
    unsigned cmd = inbox->command;
    if (size < 2 || size > offsetof(PcDuelInbox, flags) || (size & 1))
        abort();
    unsigned words = size / 2 - 1;
    if (cmd < 32 && words < minimum_words[cmd])
        abort();
    if ((cmd == 11 || cmd == 12) && (payload[0] > REACTION_LIMIT || words < 1u + 3u * payload[0]))
        abort();
    if (cmd == 25 && size >= 24 && words < (events->secondary_count > 1 ? 24u : 12u))
        abort();
    if (cmd == 2 && !begin)
        abort();
    Ov002_AdjustLinkMessageBalance(inbox->command, 0);
    switch (inbox->command) {
    case 0:
        return 1;
    case 2:
        inbox->flags |= 1;
        Ov002_SendShortLinkMessage(3, 0, 0, 0);
        begin();
        return 1;
    case 3:
        inbox->flags |= 1;
        return 1;
    case 21:
        Ov002_CopyDuelBytes(&gOv002_Selection, payload, 28);
        Ov002_BeginLinkedSummonPlacement();
        return 1;
    case 22:
        Ov002_CopyDuelBytes(&gOv002_Selection, payload, 28);
        return 1;
    case 23:
        inbox->flags |= 2;
        return 1;
    case 9:
        Ov002_RecordEvent(payload[0], payload[1] | ((u32)payload[2] << 16));
        return 1;
    case 10:
        switch (payload[0]) {
        case 1:
            Ov002_BeginEventGroup();
            break;
        case 2:
            Ov002_BeginEventGroupKeepingEvents();
            break;
        case 0:
            Ov002_EndEventGroup();
            break;
        }
        return 1;
    case 12:
        events->depth = 0;
        events->reply_step = 0;
        events->reply_chain = 0;
        inbox->flags |= 0x10;
        /* fall through */
    case 11:
        n = payload[0];
        events->reactions.count = n;
        src = payload;
        ++src;
        for (i = 0; i < n; i++) {
            events->reactions.kind[i] = src[0];
            events->reactions.value[i] = src[1] | ((u32)src[2] << 16);
            src += 3;
        }
        return 1;
    case 13:
        inbox->flags |= 0x20;
        return 1;
    case 14:
        d->selectionPlayer = gOv002_DuelInfo[1] ^ 1;
        Ov002_RecordSelectedAction(payload[0], payload[1], payload[2], 3);
        events->reactions.result = 1;
        inbox->flags |= 0x20;
        return 1;
    case 18:
        Ov002_CopyDuelBytes(secondary(payload[0]), payload + 1, 24);
        return 1;
    case 19:
        events->depth = payload[0];
        return 1;
    case 20:
        Ov002_QueuePackedEffect(payload[0], payload[1] | ((u32)payload[2] << 16), payload[5],
                            payload[3] | ((u32)payload[4] << 16));
        return 1;
    case 15:
        events->depth = payload[0];
        events->reply_step = 0;
        events->reply_chain = 1;
        inbox->flags |= 0x10;
        return 1;
    case 16:
        inbox->flags |= 0x20;
        return 1;
    case 17:
        d->selectionPlayer = gOv002_DuelInfo[1] ^ 1;
        Ov002_RecordSelectedAction(payload[0], payload[1], payload[2], 3);
        events->reactions.result = 1;
        inbox->flags |= 0x20;
        return 1;
    case 30:
        latch_request(gOv002_DuelInfo[1], payload[0], payload + 1, 8);
        d->requestRemote = 1;
        return 1;
    case 31:
        Ov002_CopyDuelBytes(d->replyValues, payload, 16);
        inbox->flags |= 0x200;
        return 1;
    case 28:
        i = payload[0];
        events->depth = i;
        Ov002_CopyDuelBytes(secondary(i), payload + 1, 24);
        gOv002_LinkHandlerStep[1] = 0;
        inbox->flags |= 0x1000;
        return 1;
    case 29:
        inbox->flags |= 0x2000;
        Ov002_CopyDuelBytes(secondary(events->depth), payload, 24);
        return 1;
    case 26:
        i = payload[0];
        events->depth = i;
        Ov002_CopyDuelBytes(secondary(i), payload + 1, 24);
        gOv002_LinkAnswerSteps[0] = 0;
        inbox->flags |= 0x400;
        return 1;
    case 27:
        inbox->flags |= 0x800;
        Ov002_CopyDuelBytes(secondary(events->depth), payload, 24);
        return 1;
    case 24:
        i = payload[0];
        rec = secondary(i);
        events->depth = i;
        Ov002_CopyDuelBytes(rec, payload + 1, 24);
        if (!rec->flag1) {
            if (!Card_IsMonster(rec->id) && gOv002_DuelInfo[1] == (rec->side ^ rec->flag14)) {
                if (rec->index >= 256)
                    abort();
                d->records[rec->index].known = 1;
            }
            Ov002_RecordSpellTrapActivation(rec, events->depth);
        }
        if (!Ov002_CanResolveLink(rec)) {
            Ov002_SendShortLinkMessage(25, 0, 0, 0);
            return 1;
        }
        gOv002_LinkAnswerSteps[1] = 0;
        inbox->flags |= 0x4000;
        return 1;
    case 25:
        events->result = 0;
        if (size < 24)
            return 1;
        if (!events->secondary_count || events->secondary_count > 16)
            abort();
        if (events->secondary_count > 1)
            Ov002_CopyDuelBytes(secondary(events->secondary_count - 2), payload, 48);
        else
            Ov002_CopyDuelBytes(secondary(events->secondary_count - 1), payload, 24);
        return 1;
    case 6:
        return 1;
    case 7:
        Ov002_ReceiveCommand(payload[0], payload[1], payload[2], payload[3]);
        return 1;
    case 8:
        inbox->flags |= 8;
        return 1;
    case 1:
        d->linkEnded = 1;
        return 0;
    default:
        Ov002_SendShortLinkMessage(1, 0, 0, 0);
        d->linkEnded = 1;
        return 0;
    }
}
