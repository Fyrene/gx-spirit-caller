#include "replies/selector.h"
#include "links/reply.h"
int Ov002_AiGetHighestPositionStat(int player);
int Ov002_GetSlotBaseDefense(int player, int slot);
int Ov002_RunCanActivateTest(void *, void *);

static int check_ai_replies(void) {
    LegacyEvents *events = &gOv002_Chain, saved = *events;
    Ov002Duel *d = &gOv002_Duel;
    int original = gOv002_AiState;
    const PcAiEntry *chain = &gOv002_AiChainReplyRules[11], *ordinary = &gOv002_AiEventReplyCards[199];
    REQUIRE(chain->card == 0x197a && ordinary->card == 0x1b02);
    for (int side = 0; side < 2; ++side) {
        memset(events, 0, sizeof *events);
        memset(d, 0, sizeof *d);
        d->turnPlayer = side;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        PcAiCard card = {.id = chain->card, .side = side, .slot = 7, .kind = 3, .flag14 = 1, .index = 219};
        PcTrigger other = {.id = 0x12e5, .side = 1 - side};
        REQUIRE(card.location == (side | (7 << 1) | (3 << 6) | (1 << 14)) && card.copy_bits == (219 << 6));
        REQUIRE(chain->function(&card, &other));
        other.id = 4009;
        REQUIRE(!chain->function(&card, &other));
        card.id = ordinary->card;
        REQUIRE(!ordinary->function(&card, NULL) && ordinary->function(&card, &other));
        REQUIRE(!Ov002_AiChooseChainReply(side, &other) && gOv002_AiState == side);
        REQUIRE(!Ov002_AiChooseEventReply(side, NULL) && !d->selectionDone);
        REQUIRE(!Ov002_AiGetHighestPositionStat(side));
        Ov002Slot *slot = &d->players[side].slots[2];
        *slot = (Ov002Slot){.active = 1, .card = {.id = 4007, .player = side}};
        REQUIRE(Ov002_AiGetHighestPositionStat(side) == 3000 && Ov002_GetSlotBaseDefense(side, 2) == 2500);
        slot->value = 1;
        REQUIRE(Ov002_AiGetHighestPositionStat(side) == 2500);
        REQUIRE(Ov002_RunCanActivateTest(&other, NULL) == 1);
    }
    *events = saved;
    gOv002_AiState = original;
    memset(d, 0, sizeof *d);
    puts("EUR AI chain and ordinary answers, both sides, slot posture and callbacks OK");
    return 0;
}
