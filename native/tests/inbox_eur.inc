#include "menu/reply_value.h"
#include "links/inbox.h"
static int check_duel_inbox(void) {
    PcDuelInbox *in = &data_ov002_022cd968, old = *in;
    LegacyEvents *e = &data_ov002_022ce288, saved = *e;
    Ov002Duel *d = &data_ov002_022cf16c;
    Ov002Selection selection = data_ov002_022cd300;
    extern int data_ov002_022cd73c[];
    int Link_Receive(int channel, void *destination);
    int Link_IsConnected(void);
    u8 previous = data_ov002_022cdc74[1];
    REQUIRE(!Link_IsConnected() && !Link_Receive(5, in) && !memcmp(in, &old, sizeof old));
    int local = data_ov002_022cd73c[1];
    for (int side = 0; side < 2; side++) {
        data_ov002_022cd73c[1] = side;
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
        data_ov002_022cdc74[1] = 4;
        REQUIRE(pc_receive_duel_packet(28, NULL) && e->depth == 15 && !data_ov002_022cdc74[1]);
        REQUIRE(!memcmp(&e->entries[47], &trigger, sizeof trigger) && in->flags == 0x1000);
        *in = (PcDuelInbox){.command = 30, .payload = {7, 1, 2, 3, 4, 5, 6, 7, 8}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(20, NULL) && d->requestPlayer == side && d->requestKind == 7 &&
                d->requestRemote == 1 && d->requestActive &&
                !memcmp(d->requestValues, in->payload + 1, 16));
        *in = (PcDuelInbox){.command = 31, .payload = {1, 2, 3, 4, 5, 6, 7, 9}, .flags = 1u << 15};
        REQUIRE(pc_receive_duel_packet(18, NULL) && in->flags == 0x200 &&
                !memcmp(d->replyValues, in->payload, 16));
        REQUIRE(func_ov002_0226b3f0() == 2);
        *in = (PcDuelInbox){.command = 21, .flags = 1u << 15};
        Ov002Selection prompt = {
            .player = side, .card = 4009, .phase = 4, .part1 = 42, .list = {1, 2, 3}};
        memcpy(in->payload, &prompt, sizeof prompt);
        REQUIRE(pc_receive_duel_packet(30, NULL) && data_ov002_022cd300.card == 4009 &&
                !data_ov002_022cd300.phase && !data_ov002_022cd300.part1 && data_ov002_022cd300.flag6 &&
                data_ov002_022cd300.flag7 && data_ov002_022cd300.list[2] == 3);
        in->command = 22;
        REQUIRE(pc_receive_duel_packet(30, NULL) &&
                !memcmp(&prompt, &data_ov002_022cd300, sizeof prompt));
        in->command = 1;
        REQUIRE(!pc_receive_duel_packet(2, NULL) && d->linkEnded);
    }
    data_ov002_022cdc74[1] = previous;
    *in = old;
    *e = saved;
    data_ov002_022cd73c[1] = local;
    data_ov002_022cd300 = selection;
    memset(d, 0, sizeof *d);
    puts("EUR packet decoder, both players, reactions, requests, selection and disconnect OK");
    return 0;
}
