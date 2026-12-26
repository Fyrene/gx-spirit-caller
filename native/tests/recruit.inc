#include "card_list.h"
#include "list_owner.h"
/* Continue the first battle through the hand limit, the next AI attack,
 * a live activation prompt and deck selection. Input only. */
static int check_recruit(Ov002Duel *duel, int delay) {
    static const struct {
        int tick, key;
    } pulses[] = {{3250, 2},  {3320, 16}, {3390, 1}, {3550, 2}, {3610, 16}, {3670, 1}, {4300, 1},
                  {4450, 2},  {4510, 16}, {4570, 1}, {4750, 2}, {4810, 16}, {4870, 1}, {5060, 2},
                  {5120, 16}, {5180, 1},  {5350, 1}, {6550, 1}, {6800, 1},  {7050, 1}};
    size_t next = 0;
    const char *defeat = getenv("GX_TEST_DEFEAT");
    const char *choice = defeat ? "cancel" : getenv("GX_TEST_RECRUIT");
    int cancel = !strcmp(choice, "cancel"), alternate = !strcmp(choice, "second");
    unsigned expected = alternate ? 4522 : 4358;
    int declined = 0;
    int discard = 0, damage = 0, offer = 0, list = 0, summon = 0, returned = 0;
    Ov002Player *player = duel->players;
    LegacyEvents *events = &data_ov002_022ce288;
    for (int tick = 3201; tick <= 7600 + delay; tick++) {
        unsigned keys = 0;
        if (next < sizeof pulses / sizeof pulses[0] && tick == pulses[next].tick + delay)
            keys = pulses[next++].key;
        if (cancel && tick >= 6550 + delay)
            keys = tick == 6550 + delay ? 2 : 0;
        if (alternate && tick == 6980 + delay)
            keys = 16;
        CHECK(!pc_duel_step(keys, 0, 0, 0));
        if (!discard && duel->turnCount == 4 && duel->selectionKind == 9 && duel->selectionActive &&
            player->handCount == 7)
            discard = tick;
        if (discard && !damage && duel->turnCount == 5 && player->lifePoints == 7900 &&
            player->handCount == 6)
            damage = tick;
        if (damage && !offer && events->first_result == 1 && !player->slots[2].card.id)
            offer = tick;
        if (offer && !list && events->result == 0x7c && data_ov002_022cdc78.count == 6 &&
            player->deckCount == 32)
            list = tick;
        if (offer && !declined && events->first_result == 2 && !duel->dialogResult)
            declined = tick;
        if (list && !summon && player->slots[2].card.id == expected && player->deckCount == 31)
            summon = tick;
        if ((cancel ? declined : summon) && !returned && duel->turnCount == 6 && !duel->turnPlayer &&
            !duel->phase && duel->selectionActive)
            returned = tick;
        if (tick == 6900 + delay || tick == 7150 + delay || tick == 7550 + delay ||
            getenv("GX_ALL_3D")) {
            static PcSurface main_surface;
            static PcScreen lower;
            size_t bad = 0;
            CHECK(pc_present_duel(&main_surface, &lower, &bad));
        }
        CHECK(pc_finish_tick());
    }
    printf("recruit discard %d damage %d offer %d list %d summon %d return %d\n", discard, damage,
           offer, list, summon, returned);
    if (cancel) {
        CHECK(next == sizeof pulses / sizeof pulses[0] && returned > declined && declined > offer &&
              offer > damage && damage > discard && discard && !list && !summon);
        CHECK(player->lifePoints == 7900 && duel->players[1].lifePoints == 8000 &&
              !player->slots[2].card.id && player->deckCount == 32);
        printf("declined at %d, deck unchanged\n", declined);
        if (defeat)
            return check_defeat(duel, delay + 700, !strcmp(defeat, "hold"));
        return 0;
    }
    CHECK(!declined && data_ov002_022cdc78.index == alternate);
    CHECK(next == sizeof pulses / sizeof pulses[0] && returned > summon && summon > list &&
          list > offer && offer > damage && damage > discard && discard);
    CHECK(player->lifePoints == 7900 && duel->players[1].lifePoints == 8000 &&
          player->slots[2].card.id == expected && player->deckCount == 31);
    printf("selected %u via list row %d\n", expected, alternate);
    return 0;
}
