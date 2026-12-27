#include "links/reply.h"
#include "links/dispatch.h"
#include "game/ov002_selection.h"
int func_ov002_021c3d84(int);
int func_ov002_021c2850(int, int, int);
int func_ov002_021c2798(int, int, unsigned, unsigned);
int func_ov002_02255e54(void);
int func_ov002_0225490c(void);
void func_ov002_021d1b70(void);
#include "review_resolver.h"
#include "effect_actions.inc"
#include "resolver_batch.inc"
#include "resolver_steps.inc"
#include "resolver_moves.inc"
#include "resolver_contracts.inc"
#include "resolver_requests.inc"
#include "resolver_chain.inc"
#include "resolver_slots.inc"
#include "resolver_life.inc"
#include "resolver_zone.inc"
#undef pc_resolve_effect
static int check_trigger_links(void) {
    PcCommandQueue *q = &data_ov002_022ce950, old_queue = *q;
    LegacyEvents *events = &data_ov002_022ce288, old_events = *events;
    PcTrigger *old_owner = pc_swap_list_owner(NULL);
    Ov002Duel *d = &data_ov002_022cf16c;
    Ov002Selection old_selection = data_ov002_022cd300;
    extern int data_ov002_022cd73c[];
    extern u32 data_ov002_022cdc68;
    int old_local = data_ov002_022cd73c[1];
    u32 old_flags = data_ov002_022cdc68;
    for (int side = 0; side < 2; side++) {
        data_ov002_022cd73c[1] = side;
        for (int chain = 0; chain < 2; chain++) {
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            data_ov002_022cdc68 = 0;
            events->reply_step = 2;
            events->reply_chain = chain;
            events->reactions.count = 1;
            REQUIRE(pc_continue_reply(events, d) && !events->reactions.count);
            REQUIRE(data_ov002_022cdc68 == (1u << 15));
            d->dialogResult = d->selectionDone = 1;
            REQUIRE(!pc_continue_reply(events, d) && events->reply_step == 3 && !d->selectionDone);
            REQUIRE(!pc_continue_reply(events, d) && events->reply_step == 4 &&
                    d->selectionKind == 4 + chain && d->selectionPlayer == side);
            REQUIRE(!pc_continue_reply(events, d) && events->reply_step == 5);
            events->reply_step = 4;
            d->selectionDone = 1;
            d->selectedAction = 1;
            REQUIRE(!pc_continue_reply(events, d) && events->reply_step == 3 && d->actionRunning);
            REQUIRE(!pc_continue_reply(events, d) && !d->actionRunning && events->reply_step == 4);
            d->selectionDone = 1;
            d->selectedAction = 3;
            REQUIRE(!pc_continue_reply(events, d) && !d->selectionDone && events->reply_step == 10);
            REQUIRE(pc_continue_reply(events, d) && data_ov002_022cdc68 == (2u << 15));
        }
    }
    data_ov002_022cd73c[1] = old_local;
    data_ov002_022cdc68 = old_flags;
    memset(events, 0, sizeof *events);
    events->primary_count = 3;
    events->entries[0].id = 4009;
    events->entries[1] = (PcTrigger){.id = 0x1300, .value = 0x12345678};
    events->entries[2].id = 0x1517;
    REQUIRE(func_ov002_021e72a8() && events->primary_count == 2 && events->secondary_count == 1);
    REQUIRE(events->chain_active && !events->chain_step && events->entries[32].id == 0x1300 &&
            events->entries[32].value == 0x12345678 && events->entries[1].id == 0x1517);
    REQUIRE(func_ov002_021e72a8() && events->primary_count == 1 && events->entries[32].id == 0x1517);
    REQUIRE(func_ov002_021e72a8() && !events->chain_active && !events->secondary_count &&
            events->primary_count == 1 && events->entries[0].id == 4009);
    for (int side = 0; side < 2; side++) {
        memset(q, 0, sizeof *q);
        memset(events, 0, sizeof *events);
        memset(d, 0, sizeof *d);
        q->active = 1;
        func_ov002_021d1b70();
        REQUIRE(!q->active);
        d->turnPlayer = side;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        Ov002Player *p = &d->players[side];
        REQUIRE(!func_ov002_021c3d84(side));
        p->handCount = 2;
        p->hand[0] = (Ov002CardWord){.id = 4007, .player = side, .index = 3};
        p->hand[1] = (Ov002CardWord){.id = 4009, .player = side, .index = 4};
        REQUIRE(func_ov002_021c3d84(side) == 1);
        REQUIRE(p->hand[0].id == 4009 && p->hand[1].id == 4007 && d->randomSeed == 0x269ec3);
        data_ov002_022cd300 = (Ov002Selection){.player = side, .index = 8 + side};
        TargetFilter hand = pc_battle_target_filter(7, 0x022716a8);
        REQUIRE(!hand(side, 11, 0) && hand(side, 11, 1) == 0x800 && !hand(1 - side, 11, 1));
        REQUIRE(!pc_request_filter(9, 0x022716a8) && pc_request_filter(9, 0x02271278));
        REQUIRE(!func_ov002_021c2850(side, 4, 0));
        p->slots[6].card.id = 0x12d3;
        REQUIRE(!func_ov002_021c2850(side, 6, 0));
        events->depth = 1;
        PcTrigger *prev = &events->entries[32], *card = prev + 1;
        *prev = (PcTrigger){.side = side, .slot = 4, .target_count = 1};
        prev->target_slots[0] = (3 << 1) | (1 - side);
        REQUIRE(func_ov002_021c2798(1 - side, 3, side, 4));
        REQUIRE(!func_ov002_021c2798(side, 3, side, 4));
        *card = (PcTrigger){.id = 0x10fe, .side = side};
        data_ov002_022cdc74[1] = data_ov002_022cdc76[0] = data_ov002_022cdc76[1] = 0;
        events->callback_step = 99;
        events->first_result = 77;
        events->second_result = 66;
        REQUIRE(!func_ov002_02269758() && card->disabled && pc_list_owner() == card);
        REQUIRE(!events->callback_step && !events->first_result && events->second_result == 66 &&
                data_ov002_022cdc74[1] == 2);
        REQUIRE(!func_ov002_02269874() && card->blocked && !events->second_result);
        REQUIRE(card->target_base == 1 && card->target_slots[0] == 1 - side &&
                data_ov002_022cdc76[0] == 2);
        REQUIRE(!func_ov002_022699a4() && !events->result && data_ov002_022cdc76[1] == 2);
        REQUIRE(q->count && q->entries[0].number == (0x25 | ((1 - side) << 15)) &&
                q->entries[0].kind == 500 && q->entries[0].flags == 0x10fe);
        REQUIRE(d->players[1 - side].lifePoints == 8000);
        memset(q, 0, sizeof *q);
        p->slots[7] =
            (Ov002Slot){.card = {.id = 0x1306, .player = side, .index = 2}, .active = 1, .counter = 2};
        REQUIRE(func_ov002_0225490c() == 1 && q->count >= 3);
        p->slots[11].chain = 2;
        d->nodes[2] = (Ov002Node){.kind = 2, .pair = 0x123b, .value = 8 + side};
        REQUIRE(func_ov002_02255e54());
    }
    pc_swap_list_owner(old_owner);
    REQUIRE(!check_effect_actions());
    REQUIRE(!check_resolver_batch());
    REQUIRE(!check_resolver_steps());
    REQUIRE(!check_resolver_moves());
    REQUIRE(!check_resolver_contracts());
    REQUIRE(!check_resolver_requests());
    REQUIRE(!check_resolver_chain());
    REQUIRE(!check_resolver_slots());
    REQUIRE(!check_resolver_life());
    REQUIRE(!check_resolver_zone());
    *events = old_events;
    *q = old_queue;
    data_ov002_022cd300 = old_selection;
    memset(data_ov002_022cdc74, 0, 2);
    memset(data_ov002_022cdc76, 0, 2);
    puts("EUR triggers: remote choice and resolution, 500 damage queued, shuffle, filters and hand "
         "removal OK");
    return 0;
}
