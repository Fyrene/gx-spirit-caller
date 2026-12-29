/* Differential witnesses for the original control-flow restorations.
 * Link this same test against the old or the restored translation units. */
#include "game/ov002_duel.h"
#include "duel_commands.h"
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define REQUIRE(expr) do { \
    if (!(expr)) { fprintf(stderr, "test failed: %s (%d)\n", #expr, __LINE__); abort(); } \
} while (0)

Ov002Duel gOv002_Duel;
static unsigned layout;
static unsigned word_calls, departure_calls, summon_calls;
static int call_player, call_area, call_index, call_flags, call_kind, call_active, call_mode;
static Ov002CardWord word;

void Ov002_DiscardHandCardForHandLimit(int player, int index);
void Ov002_DiscardHandCardAsCost(int player, int index);
void Ov002_SendHandCardAsCost(int player, int index);
int Ov002_HasExodiaInHand(int player);
void Ov002_RequestShowOtherDeck(int side);
void Ov002_AiSaveMonsterRows(void *backup, int player);
void Ov002_AiRestoreMonsterRows(void *backup, int player);
int Ov002_HitTestPhaseBar(int *buttons, int x, int y, int mask);
extern const int gOv002_PhaseBarHeights[6];

int Card_HasSameName(int a, int b) { return a == b; }
unsigned pc_field_layout(void) { return layout; }
void *Ov002_GetCardWord(int player, int area, int index) {
    ++word_calls;
    call_player = player; call_area = area; call_index = index;
    return &word;
}
void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags,
                                int kind, int active, int mode) {
    REQUIRE(player == call_player && card == &word);
    ++departure_calls;
    call_flags = flags; call_kind = kind; call_active = active; call_mode = mode;
}
void Ov002_StartPlayerRequest(int side, int value, u16 a, u16 b) {
    REQUIRE(side == call_player && value == 8 && a == 0 && b == 0);
    ++summon_calls;
}

static unsigned check_hand(void) {
    void (*const handlers[])(int, int) = {
        Ov002_DiscardHandCardForHandLimit, Ov002_DiscardHandCardAsCost, Ov002_SendHandCardAsCost
    };
    const int active[] = {1, 1, 0}, mode[] = {2, 1, 1};
    const int bounds[] = {INT_MIN, -2, -1, 0, 1, 79, 80, INT_MAX};
    unsigned n = 0;
    for (unsigned f = 0; f < 3; ++f) {
        for (int p = 0; p < 2; ++p) {
            for (unsigned i = 0; i < sizeof bounds / sizeof *bounds; ++i) {
                int index = bounds[i];
                word_calls = departure_calls = 0;
                handlers[f](p, index);
                REQUIRE(word_calls == (unsigned)(index >= 0));
                REQUIRE(departure_calls == word_calls);
                if (index >= 0) {
                    REQUIRE(call_player == p && call_area == 11 && call_index == index);
                    REQUIRE(call_flags == 0 && call_kind == 14 && call_active == active[f] && call_mode == mode[f]);
                }
                ++n;
            }
        }
    }
    return n;
}
static unsigned check_exodia(void) {
    unsigned n = 0;
    for (int p = 0; p < 2; ++p) {
        for (unsigned mask = 0; mask < 32; ++mask) {
            memset(&gOv002_Duel, 0, sizeof gOv002_Duel);
            Ov002Player *player = &gOv002_Duel.players[p];
            player->hand[player->handCount++].id = 4008;
            for (unsigned i = 0; i < 5; ++i) {
                if (mask & (1u << i)) player->hand[player->handCount++].id = 0xfb7 + i;
            }
            REQUIRE(Ov002_HasExodiaInHand(p) == (mask == 31));
            REQUIRE(Ov002_HasExodiaInHand(1 - p) == 0);
            n += 2;
        }
    }
    return n;
}
static unsigned check_summon(void) {
    unsigned n = 0;
    for (int p = 0; p < 2; ++p) {
        for (unsigned count = 0; count <= 80; ++count) {
            memset(&gOv002_Duel, 0, sizeof gOv002_Duel);
            gOv002_Duel.players[1 - p].deckCount = count;
            call_player = p; summon_calls = 0;
            Ov002_RequestShowOtherDeck(p);
            REQUIRE(summon_calls == (count != 0));
            ++n;
        }
    }
    return n;
}
static unsigned check_backup(void) {
    unsigned n = 0;
    for (unsigned seed = 0; seed < 256; ++seed) {
        unsigned char backup[202];
        memset(backup, 0x5a, sizeof backup);
        memset(&gOv002_Duel, 0, sizeof gOv002_Duel);
        unsigned char *all = (unsigned char *)&gOv002_Duel;
        for (size_t i = 0; i < sizeof gOv002_Duel; ++i) all[i] = (unsigned char)(i * 13 + seed);
        Ov002Duel original;
        memcpy(&original, &gOv002_Duel, sizeof original);
        Ov002_AiSaveMonsterRows(backup + 1, seed & 1);
        REQUIRE(backup[0] == 0x5a && backup[201] == 0x5a);
        REQUIRE(!memcmp(backup + 1, original.players[0].slots, 100));
        REQUIRE(!memcmp(backup + 101, original.players[1].slots, 100));
        memset(gOv002_Duel.players[0].slots, 0, 100);
        memset(gOv002_Duel.players[1].slots, 0, 100);
        Ov002_AiRestoreMonsterRows(backup + 1, seed & 1);
        REQUIRE(!memcmp(&gOv002_Duel, &original, sizeof original));
        ++n;
    }
    return n;
}
static int expected_phase(unsigned field, int x, int y, int mask) {
    if ((field & 1) ? x <= 232 : x >= 24) return -1;
    int top = (field & 2) ? 0 : 16;
    for (int i = 0; i < 6; ++i) {
        if ((mask & (1 << i)) && y >= top && y < top + 20) return i;
        top += gOv002_PhaseBarHeights[i];
    }
    return -1;
}
static unsigned check_phase(void) {
    unsigned n = 0;
    for (layout = 0; layout < 4; ++layout)
        for (int x = -1; x <= 256; ++x)
            for (int y = -1; y <= 192; ++y)
                for (int mask = 0; mask < 64; ++mask) {
                    REQUIRE(Ov002_HitTestPhaseBar(NULL, x, y, mask) == expected_phase(layout, x, y, mask));
                    ++n;
                }
    return n;
}
int main(void) {
    printf("hand=%u exodia=%u summon=%u backup=%u phase=%u\n",
           check_hand(), check_exodia(), check_summon(), check_backup(), check_phase());
    return 0;
}
