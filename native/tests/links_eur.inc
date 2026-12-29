#include "links/reply.h"
#include "links/dispatch.h"
#include "game/ov002_selection.h"
int Ov002_ShuffleClosedHand(int);
int Ov002_CheckSlotActivationProhibition(int, int, int);
int Ov002_IsSlotTargetedBySlot(int, int, unsigned, unsigned);
int Ov002_ApplyCrushCardVirus(void);
int Ov002_ApplyMagicalThorn(void);
void Ov002_CommandSeekMarker(void);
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
    PcCommandQueue *q = &gOv002_CommandQueue, old_queue = *q;
    LegacyEvents *events = &gOv002_Chain, old_events = *events;
    PcTrigger *old_owner = pc_swap_list_owner(NULL);
    Ov002Duel *d = &gOv002_Duel;
    Ov002Selection old_selection = gOv002_Selection;
    extern int gOv002_DuelInfo[];
    extern u32 gOv002_LinkState;
    int old_local = gOv002_DuelInfo[1];
    u32 old_flags = gOv002_LinkState;
    for (int side = 0; side < 2; side++) {
        gOv002_DuelInfo[1] = side;
        for (int chain = 0; chain < 2; chain++) {
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            gOv002_LinkState = 0;
            events->reply_step = 2;
            events->reply_chain = chain;
            events->reactions.count = 1;
            REQUIRE(pc_continue_reply(events, d) && !events->reactions.count);
            REQUIRE(gOv002_LinkState == (1u << 15));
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
            REQUIRE(pc_continue_reply(events, d) && gOv002_LinkState == (2u << 15));
        }
    }
    gOv002_DuelInfo[1] = old_local;
    gOv002_LinkState = old_flags;
    memset(events, 0, sizeof *events);
    events->primary_count = 3;
    events->entries[0].id = 4009;
    events->entries[1] = (PcTrigger){.id = 0x1300, .value = 0x12345678};
    events->entries[2].id = 0x1517;
    REQUIRE(Ov002_StartSummonResponseChain() && events->primary_count == 2 && events->secondary_count == 1);
    REQUIRE(events->chain_active && !events->chain_step && events->entries[32].id == 0x1300 &&
            events->entries[32].value == 0x12345678 && events->entries[1].id == 0x1517);
    REQUIRE(Ov002_StartSummonResponseChain() && events->primary_count == 1 && events->entries[32].id == 0x1517);
    REQUIRE(Ov002_StartSummonResponseChain() && !events->chain_active && !events->secondary_count &&
            events->primary_count == 1 && events->entries[0].id == 4009);
    for (int side = 0; side < 2; side++) {
        memset(q, 0, sizeof *q);
        memset(events, 0, sizeof *events);
        memset(d, 0, sizeof *d);
        q->active = 1;
        Ov002_CommandSeekMarker();
        REQUIRE(!q->active);
        d->turnPlayer = side;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        Ov002Player *p = &d->players[side];
        REQUIRE(!Ov002_ShuffleClosedHand(side));
        p->handCount = 2;
        p->hand[0] = (Ov002CardWord){.id = 4007, .player = side, .index = 3};
        p->hand[1] = (Ov002CardWord){.id = 4009, .player = side, .index = 4};
        REQUIRE(Ov002_ShuffleClosedHand(side) == 1);
        REQUIRE(p->hand[0].id == 4009 && p->hand[1].id == 4007 && d->randomSeed == 0x269ec3);
        gOv002_Selection = (Ov002Selection){.player = side, .index = 8 + side};
        TargetFilter hand = pc_battle_target_filter(7, 0x022716a8);
        REQUIRE(!hand(side, 11, 0) && hand(side, 11, 1) == 0x800 && !hand(1 - side, 11, 1));
        REQUIRE(!pc_request_filter(9, 0x022716a8) && pc_request_filter(9, 0x02271278));
        REQUIRE(!Ov002_CheckSlotActivationProhibition(side, 4, 0));
        p->slots[6].card.id = 0x12d3;
        REQUIRE(!Ov002_CheckSlotActivationProhibition(side, 6, 0));
        events->depth = 1;
        PcTrigger *prev = &events->entries[32], *card = prev + 1;
        *prev = (PcTrigger){.side = side, .slot = 4, .target_count = 1};
        prev->target_slots[0] = (3 << 1) | (1 - side);
        REQUIRE(Ov002_IsSlotTargetedBySlot(1 - side, 3, side, 4));
        REQUIRE(!Ov002_IsSlotTargetedBySlot(side, 3, side, 4));
        *card = (PcTrigger){.id = 0x10fe, .side = side};
        gOv002_LinkHandlerStep[1] = gOv002_LinkAnswerSteps[0] = gOv002_LinkAnswerSteps[1] = 0;
        events->callback_step = 99;
        events->first_result = 77;
        events->second_result = 66;
        REQUIRE(!Ov002_AnswerLinkStartEffectRequest() && card->disabled && pc_list_owner() == card);
        REQUIRE(!events->callback_step && !events->first_result && events->second_result == 66 &&
                gOv002_LinkHandlerStep[1] == 2);
        REQUIRE(!Ov002_AnswerLinkChooseTargetsRequest() && card->blocked && !events->second_result);
        REQUIRE(card->target_base == 1 && card->target_slots[0] == 1 - side &&
                gOv002_LinkAnswerSteps[0] == 2);
        REQUIRE(!Ov002_AnswerLinkResolveEffectRequest() && !events->result && gOv002_LinkAnswerSteps[1] == 2);
        REQUIRE(q->count && q->entries[0].number == (0x25 | ((1 - side) << 15)) &&
                q->entries[0].kind == 500 && q->entries[0].flags == 0x10fe);
        REQUIRE(d->players[1 - side].lifePoints == 8000);
        memset(q, 0, sizeof *q);
        p->slots[7] =
            (Ov002Slot){.card = {.id = 0x1306, .player = side, .index = 2}, .active = 1, .counter = 2};
        REQUIRE(Ov002_ApplyMagicalThorn() == 1 && q->count >= 3);
        p->slots[11].chain = 2;
        d->nodes[2] = (Ov002Node){.kind = 2, .pair = 0x123b, .value = 8 + side};
        REQUIRE(Ov002_ApplyCrushCardVirus());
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
    gOv002_Selection = old_selection;
    memset(gOv002_LinkHandlerStep, 0, 2);
    memset(gOv002_LinkAnswerSteps, 0, 2);
    puts("EUR triggers: remote choice and resolution, 500 damage queued, shuffle, filters and hand "
         "removal OK");
    return 0;
}
