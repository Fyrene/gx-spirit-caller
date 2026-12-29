#include "menu/reply_value.h"
#include "links/inbox.h"
static int check_duel_inbox(void) {
    PcDuelInbox *in = &gOv002_LinkBuffer, old = *in;
    LegacyEvents *e = &gOv002_Chain, saved = *e;
    Ov002Duel *d = &gOv002_Duel;
    Ov002Selection selection = gOv002_Selection;
    extern int gOv002_DuelInfo[];
    int Link_Receive(int channel, void *destination);
    int Link_IsConnected(void);
    u8 previous = gOv002_LinkHandlerStep[1];
    REQUIRE(!Link_IsConnected() && !Link_Receive(5, in) && !memcmp(in, &old, sizeof old));
    int local = gOv002_DuelInfo[1];
    for (int side = 0; side < 2; side++) {
        gOv002_DuelInfo[1] = side;
        memset(e, 0, sizeof *e);
        memset(d, 0, sizeof *d);
        *in = (PcDuelInbox){
            .command = 12, .payload = {2, 4, 0x56ab, 0xf004, 17, 1, 2}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(16, NULL) && in->flags == 16 && !e->reply_chain);
        REQUIRE(e->reactions.count == 2 && e->reactions.kind[1] == 17 &&
                e->reactions.value[0] == 0xf00456ab && e->reactions.value[1] == 0x20001);
        *in = (PcDuelInbox){.command = 15, .payload = {3}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(4, NULL) && e->depth == 3 && e->reply_chain && in->flags == 16);
        *in = (PcDuelInbox){.command = 28, .payload = {15}, .flags = 1u << 15};
        PcTrigger trigger = {.id = 0x10fe, .side = side, .value = 0x81234567};
        memcpy(in->payload + 1, &trigger, sizeof trigger);
        gOv002_LinkHandlerStep[1] = 4;
        REQUIRE(pc_receive_duel_packet(28, NULL) && e->depth == 15 && !gOv002_LinkHandlerStep[1]);
        REQUIRE(!memcmp(&e->entries[47], &trigger, sizeof trigger) && in->flags == 0x1000);
        *in = (PcDuelInbox){.command = 30, .payload = {7, 1, 2, 3, 4, 5, 6, 7, 8}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(20, NULL) && d->requestPlayer == side && d->requestKind == 7 &&
                d->requestRemote == 1 && d->requestActive &&
                !memcmp(d->requestValues, in->payload + 1, 16));
        *in = (PcDuelInbox){.command = 31, .payload = {1, 2, 3, 4, 5, 6, 7, 9}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(18, NULL) && in->flags == 0x200 &&
                !memcmp(d->replyValues, in->payload, 16));
        REQUIRE(Ov002_GetSecondReplyValue() == 2);
        *in = (PcDuelInbox){.command = 21, .flags = 1u << 15};
        Ov002Selection prompt = {
            .player = side, .card = 4009, .phase = 4, .part1 = 42, .list = {1, 2, 3}};
        memcpy(in->payload, &prompt, sizeof prompt);
        REQUIRE(pc_receive_duel_packet(30, NULL) && gOv002_Selection.card == 4009 &&
                !gOv002_Selection.phase && !gOv002_Selection.part1 && gOv002_Selection.flag6 &&
                gOv002_Selection.flag7 && gOv002_Selection.list[2] == 3);
        in->command = 22;
        REQUIRE(pc_receive_duel_packet(30, NULL) &&
                !memcmp(&prompt, &gOv002_Selection, sizeof prompt));
        in->command = 1;
        REQUIRE(!pc_receive_duel_packet(2, NULL) && d->linkEnded);
    }
    gOv002_LinkHandlerStep[1] = previous;
    *in = old;
    *e = saved;
    gOv002_DuelInfo[1] = local;
    gOv002_Selection = selection;
    memset(d, 0, sizeof *d);
    puts("EUR packet decoder, both players, reactions, requests, selection and disconnect OK");
    return 0;
}
