#include "replies/selector.h"
#include "links/reply.h"
int func_ov002_02280ad8(int player);
int Ov002_GetSlotBaseDefense(int player, int slot);
int func_ov002_02257594(void *, void *);

static int check_ai_replies(void) {
    LegacyEvents *events = &data_ov002_022ce288, saved = *events;
    Ov002Duel *d = &data_ov002_022cf16c;
    int original = data_ov002_022cd524;
    const PcAiEntry *chain = &data_ov002_022c86b8[11], *ordinary = &data_ov002_022c89a0[199];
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
        REQUIRE(!func_ov002_0228c330(side, &other) && data_ov002_022cd524 == side);
        REQUIRE(!func_ov002_0228c1d0(side, NULL) && !d->selectionDone);
        REQUIRE(!func_ov002_02280ad8(side));
        Ov002Slot *slot = &d->players[side].slots[2];
        *slot = (Ov002Slot){.active = 1, .card = {.id = 4007, .player = side}};
        REQUIRE(func_ov002_02280ad8(side) == 3000 && Ov002_GetSlotBaseDefense(side, 2) == 2500);
        slot->value = 1;
        REQUIRE(func_ov002_02280ad8(side) == 2500);
        REQUIRE(func_ov002_02257594(&other, NULL) == 1);
    }
    *events = saved;
    data_ov002_022cd524 = original;
    memset(d, 0, sizeof *d);
    puts("EUR AI chain and ordinary answers, both sides, slot posture and callbacks OK");
    return 0;
}
