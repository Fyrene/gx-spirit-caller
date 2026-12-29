/* Observe the EUR material request at its UI and command boundaries.
 * State, card locations, callbacks, request IDs and updates are real. */
#include "request/request.h"
#include "game/ov002_selection.h"
#include "trial/fusion.h"
#include "list_owner.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern int Ov002_ChooseExtraDeckSummonMaterials(void);
extern int Ov002_FilterExtraDeckSummonMaterial(int, int, int);
extern int gOv002_PlayerTypes[];
static TargetFilter filter;
static int prompt, removed[3], nremoved, shuffle;
static int side, ai, contact, prohibited, free_zones, usable;

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); abort(); } } while (0)
void Ov002_ShowPrompt(int p, int msg) { CHECK(p == side); prompt = msg; }
void Ov002_StartKind7LocalSelection(int reference) {
    CHECK(!ai && reference == 0x02274ae0);
    filter = pc_request_filter(7, reference);
}
void Ov002_AiPickTarget(int p, int id, TargetFilter f) {
    CHECK(ai && p == side && id == gOv002_Selection.card);
    filter = f;
}
int Ov002_IsSlotProhibited(int p, int n) { CHECK(p == side && n >= 0 && n <= 10); return prohibited; }
int Ov002_CountFreeMonsterZones(int p) { CHECK(p == side); return free_zones; }
int Ov002_IsZoneUsable(int p, int n) { CHECK(p == side && n >= 0 && n <= 10); return usable; }
int Ov002_RemoveOwnSlotFromPlay(int p, int n, int a) {
    CHECK(!contact && p == side && !a && nremoved < 3);
    removed[nremoved++] = n;
    return 0;
}
int Ov002_ReturnSlotToDeckByCardId(int p, int n, int a, u16 b) {
    CHECK(contact && p == side && !a && !b && nremoved < 3);
    removed[nremoved++] = n;
    return 0;
}
void Ov002_QueueDeckShuffle(int p) { CHECK(p == side); ++shuffle; }

/* Cases from the EUR phase-zero switch, tested in every order. */
static const u16 cases[][4] = {
    {0x15b1,0x15b0,0x1580}, {0x15b4,0x15b3,0x15b0,0x1580},
    {0x15f9,0x15b3,0x1580}, {0x15fa,0x15b3,0x15b0},
    {0x1953,0x194b,0x1947}, {0x1954,0x15b4,0x1953},
    {0x1a6d,0x1a74,0x19fd}, {0x1a6e,0x1a70,0x19fd}, {0x1a6f,0x1a75,0x19fd},
    {0x1b4c,0x1a73,0x19fd}, {0x1b4d,0x1a71,0x19fd}, {0x1b4e,0x1a72,0x19fd}
};

static const int orders[][3] = {
    {0,1,2}, {1,0,2}, {0,2,1}, {2,0,1}, {1,2,0}, {2,1,0}
};

static void run(const u16 *row, int start, int cancel, const int *order) {
    Ov002Selection *s = &gOv002_Selection;
    Ov002Duel *d = &gOv002_Duel;
    int count = row[3] ? 3 : 2;
    contact = row[0] >= 0x1a6d;
    *s = (Ov002Selection){.player = side, .card = row[0]};
    *d = (Ov002Duel){.turnPlayer = 1 - side};
    gOv002_PlayerTypes[side] = ai;
    gOv002_Chain.list_start = start;
    prompt = shuffle = nremoved = 0;
    CHECK(!Ov002_ChooseExtraDeckSummonMaterials() && s->phase == 1);
    CHECK(prompt == (contact ? 0x4c : 0x46) && pc_fusion_work.count == count);
    CHECK((uintptr_t)&pc_fusion_work == (uintptr_t)&gOv002_Chain + 0x69c);
    CHECK((uintptr_t)gOv002_FusionMaterials == (uintptr_t)&gOv002_Chain + 0x6b4);
    for (int j = 0; j < count; ++j) {
        int n = 7 - j;
        d->players[side].slots[n].card = (Ov002CardWord){.id = row[order[j]+1], .index = n, .player = side};
        filter = NULL;
        CHECK(!Ov002_ChooseExtraDeckSummonMaterials() && s->phase == 2 && filter == Ov002_FilterExtraDeckSummonMaterial);
        prohibited = 1;
        CHECK(!filter(side, n, 0));
        prohibited = free_zones = usable = 0;
        CHECK(!filter(1-side, n, 0) && !filter(side, 11, 0) && !filter(side, n, 0));
        usable = 1;
        CHECK(filter(side, n, 0) == 0x800);
        usable = 0;
        free_zones = 1;
        CHECK(filter(side, n, 0) == 0x800);
        d->selectedPlayer = side;
        d->selectedArea = n;
        d->selectedIndex = 0;
        d->selectionDone = 1;
        d->selectedAction = cancel ? 0 : 11;
        CHECK(!Ov002_ChooseExtraDeckSummonMaterials());
        if (cancel) {
            CHECK(!s->phase && !nremoved && !shuffle);
            return;
        }
        CHECK(gOv002_Chain.list_ring[(start+j)&127] == 2*n+side);
        CHECK(!filter(side, n, 0));
    }
    for (int j = 0; j < count; ++j) {
        CHECK(s->phase == 3 && !Ov002_ChooseExtraDeckSummonMaterials());
        CHECK(nremoved == j+1 && removed[j] == 7-j);
    }
    CHECK(shuffle == contact && s->phase == 4 && Ov002_ChooseExtraDeckSummonMaterials() == 1);
}
int main(void) {
    unsigned runs = 0;
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; ++i)
        for (side = 0; side < 2; ++side)
            for (ai = 0; ai < 2; ++ai)
                for (int cancel = 0; cancel < 2; ++cancel)
                    for (int order = 0; order < (cases[i][3] ? 6 : 2); ++order)
                        for (int start = 0; start < 128; ++start) {
                            run(cases[i], start, cancel, orders[order]);
                            ++runs;
                        }
    printf("material=%u\n", runs);
    return 0;
}
