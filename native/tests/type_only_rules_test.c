/* Native observer witnesses for preserved EUR condition/control flow. */
#include "effects/effects.h"
#include "list_owner.h"
#include "attack/stats.h"
#include "life_hud.h"
#include "game/scene2d.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define REQUIRE(expr) do { \
    if (!(expr)) { fprintf(stderr, "test failed: %s (%d)\n", #expr, __LINE__); abort(); } \
} while (0)

Ov002Duel data_ov002_022cf16c;
LegacyEvents data_ov002_022ce288;
SharedState gSharedState;
static PcEffect effect;
static unsigned effect_kind, fit_calls;
static int fit_result, expected_side, expected_slot;
static PcTrigger trigger;
static int observe_fit(void *card, int side, int slot) {
    REQUIRE(card == &trigger && side == expected_side && slot == expected_slot);
    ++fit_calls;
    return fit_result;
}
PcFit *const pc_slot_tests[Fit_Count] = {[1] = observe_fit};
const PcEffect *func_ov002_02257464(void *card) {
    REQUIRE(card == &trigger);
    if (!effect_kind) return NULL;
    effect.fitsSlot = effect_kind == 1 ? Fit_None : (PcFitId)1;
    return &effect;
}
int Ov002_EffectFitsSlot(void *, int, int);
int func_ov002_022537f8(void);
int func_ov002_02280ad8(int player);
void func_ov002_022b3898(PcLifeHud *hud);
static unsigned field_calls, battle_calls;
static int field_value, battle_result;
int Ov002_CountActiveMonstersIncludingBattle(int id) { REQUIRE(id == 0x13a2); ++battle_calls; return battle_result; }
void Ov002_QueueSetFieldSpell(int id) { ++field_calls; field_value = id; }
static int attacks[5], defenses[5], stat_player, stat_next;
static unsigned stat_calls;
void func_ov002_0227b090(int player, int slot, Ov002CardStats *stats) {
    REQUIRE(player == stat_player && slot >= stat_next && slot < 5);
    stat_next = slot + 1; ++stat_calls;
    memset(stats, 0, sizeof *stats);
    stats->attack = attacks[slot]; stats->defense = defenses[slot];
}
static PcLifeHud *expected_hud;
static unsigned hud_calls, sound_calls;
void func_ov002_022b35d8(PcLifeHud *hud, int result, int unused) {
    REQUIRE(hud == expected_hud && result == (int)gSharedState.duelResult && unused == 0 && hud->countdown == 1);
    ++hud_calls;
}
int Sound_PlayEffect(int sound, int b, int c, int d) { REQUIRE(sound == 0x5e && b == -1 && c == 0 && d == 1); ++sound_calls; return 0; }

static unsigned check_fit(void) {
    unsigned n = 0;
    for (effect_kind = 0; effect_kind < 3; ++effect_kind)
        for (expected_side = 0; expected_side < 2; ++expected_side)
            for (expected_slot = 0; expected_slot <= 10; ++expected_slot)
                for (unsigned flags = 0; flags < 16; ++flags)
                    for (fit_result = -1; fit_result <= 2; ++fit_result) {
                        data_ov002_022cf16c.players[expected_side].slots[expected_slot].flags = flags;
                        data_ov002_022ce288.fit_flag = 7; fit_calls = 0;
                        int expected = effect_kind < 2 ? 1 : (flags & 4u) ? 0 : fit_result;
                        REQUIRE(Ov002_EffectFitsSlot(&trigger, expected_side, expected_slot) == expected);
                        REQUIRE(data_ov002_022ce288.fit_flag == (effect_kind < 2 ? 7 : 0));
                        REQUIRE(fit_calls == (unsigned)(effect_kind == 2 && !(flags & 4u)));
                        ++n;
                    }
    return n;
}
static unsigned check_field(void) {
    unsigned n = 0;
    for (unsigned a = 0; a < 16; ++a)
        for (unsigned b = 0; b < 16; ++b)
            for (unsigned leaving = 0; leaving < 4; ++leaving)
                for (battle_result = 0; battle_result < 2; ++battle_result)
                    for (int current = 0; current < 4; ++current) {
                        memset(&data_ov002_022cf16c, 0, sizeof data_ov002_022cf16c);
                        int ids[] = {0, 4008, 4009, 0x10f4};
                        data_ov002_022cf16c.fieldSpell = ids[current];
                        data_ov002_022cf16c.leavingSlots = ((leaving & 1u) << 10) | ((leaving & 2u) << 25);
                        unsigned v[2] = {a, b}; int result = 0;
                        for (unsigned side = 0; side < 2; ++side) {
                            Ov002Slot *s = &data_ov002_022cf16c.players[side].slots[10];
                            s->card.id = (v[side] & 1u) ? ids[side + 1] : 0;
                            s->active = (v[side] >> 1) & 1u;
                            s->flags = (v[side] >> 2) << 1;
                            if (s->card.id && s->active && !(s->flags & 6u) && !(leaving & (1u << side))) result = s->card.id;
                        }
                        int expect_battle = result == 0;
                        if (expect_battle && battle_result) result = 0x10f4;
                        field_calls = battle_calls = 0; field_value = -1;
                        REQUIRE(func_ov002_022537f8() == (result != ids[current]));
                        REQUIRE(battle_calls == (unsigned)expect_battle);
                        REQUIRE(field_calls == (unsigned)(result != ids[current]));
                        if (field_calls) REQUIRE(field_value == result);
                        ++n;
                    }
    return n;
}
static unsigned check_maximum(void) {
    unsigned n = 0;
    for (int p = 0; p < 2; ++p)
        for (unsigned mask = 0; mask < 32; ++mask)
            for (unsigned pos = 0; pos < 32; ++pos) {
                memset(&data_ov002_022cf16c, 0, sizeof data_ov002_022cf16c);
                int expected = 0; unsigned expected_calls = 0;
                for (int i = 0; i < 5; ++i) {
                    attacks[i] = (int)((mask * 73u + (unsigned)i * 911u) % 4000) - 100;
                    defenses[i] = (int)((pos * 127u + (unsigned)i * 577u) % 4000) - 100;
                    Ov002Slot *s = &data_ov002_022cf16c.players[p].slots[i];
                    if (mask & (1u << i)) {
                        s->card.id = 4008 + i; s->value = (pos >> i) & 1u;
                        int value = s->value ? defenses[i] : attacks[i];
                        if (expected <= value) expected = value;
                        ++expected_calls;
                    }
                }
                stat_player = p; stat_next = 0; stat_calls = 0;
                REQUIRE(func_ov002_02280ad8(p) == expected && stat_calls == expected_calls);
                ++n;
            }
    return n;
}
static unsigned check_hud(void) {
    unsigned n = 0;
    for (int enabled = 0; enabled < 2; ++enabled)
        for (unsigned state = 0; state < 4; ++state)
            for (unsigned result = 0; result < 4; ++result) {
                PcLifeHud h = {0}; h.enabled = enabled; h.countdown = 7;
                gSharedState.duelType = state; gSharedState.duelResult = result;
                expected_hud = &h; hud_calls = sound_calls = 0;
                int expected = enabled && (((state == 1 || state == 2) && result != 0) || state == 3);
                func_ov002_022b3898(&h);
                REQUIRE(hud_calls == (unsigned)expected && sound_calls == hud_calls);
                REQUIRE(h.countdown == (expected ? 1 : 7));
                ++n;
            }
    return n;
}
int main(void) {
    printf("fit=%u field=%u maximum=%u hud=%u\n", check_fit(), check_field(), check_maximum(), check_hud());
    return 0;
}
