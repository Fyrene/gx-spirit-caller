#include "effects/effects.h"
#include "list_owner.h"
#include "command_queue.h"
#include "links/record.h"
#include <stdio.h>
extern PcCommandQueue data_ov002_022ce950;
extern int Ov002_AddDeckCardToHand(int, Ov002CardWord *);
extern int Ov002_QueueMoveCopyDeckToHand(int, Ov002CardWord *, int);
extern int func_ov002_022579a8(void *);
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d %s\n", __LINE__, #x); return 1; } } while (0)

static int slots(void)
{
    /* Eternal Dread checks the field zone only. Vary occupancy, identity,
       face and blocked state independently on both sides. */
    PcTrigger t = {.id = 0x1b29};
    for (unsigned state = 0; state < 256; ++state) {
        unsigned mask = 0;
        int total = 0, unblocked = 0;
        for (int p = 0; p < 2; ++p) {
            unsigned bits = (state >> (4 * p)) & 15;
            for (int i = 0; i <= 10; ++i) {
                data_ov002_022cf16c.players[p].slots[i].card.id = (bits & 1) ? 0x1a0c : 4507;
                data_ov002_022cf16c.players[p].slots[i].active = (bits & 2) != 0;
                data_ov002_022cf16c.players[p].slots[i].flags =
                    (bits & 4) | ((bits & 8) ? 64 : 0);
                CHECK(func_ov002_0225764c(&t, p, i) == (bits == 3 && i == 10));
                CHECK(!data_ov002_022ce288.fit_flag);
            }
            total += (bits & 11) == 3;
            unblocked += bits == 3;
            if (bits == 3) mask |= 1u << (10 + 16 * p);
            CHECK(Ov002_CountFittingSlotsOf(&t, p) == (bits == 3));
        }
        CHECK(Ov002_CountFittingSlots(&t) == unblocked);
        CHECK(func_ov002_022579a8(&t) == 0);
        CHECK(func_ov002_02257a44(&t) == total);
        for (int first = 0; first < 2; ++first) {
            PcCommandQueue *queue = &data_ov002_022ce950;
            queue->count = 0;
            data_ov002_022cf16c.turnPlayer = first;
            CHECK(pc_resolve_effect(&t, NULL) == 0);
            CHECK(queue->count == (unsigned)unblocked);
            unsigned command = 0;
            for (int i = 0; i < 2; ++i) {
                unsigned player = first ^ i;
                if (!(mask & (1u << (10 + 16 * player)))) continue;
                PcCommand c = queue->entries[command++];
                CHECK(c.number == (0x3c | player << 15));
                CHECK(c.kind == 10 && c.id == 2 && c.flags == 1);
            }
        }
        CHECK((unsigned)Ov002_GetFittingSlots(&t) == mask);
        CHECK(!data_ov002_022ce288.fit_flag);
        CHECK((unsigned)func_ov002_022576d8(&t) == mask);
    }
    t.id = 0;
    CHECK(Ov002_GetFittingSlots(&t) == -1 && func_ov002_022576d8(&t) == -1);
    CHECK(func_ov002_0225764c(&t, 0, 0) == 1 && !Ov002_CountFittingSlots(&t));
    return 0;
}

/* A card copy is located by its owner and index, not its current
 * controller, pointer or card ID. Inspect the move before consumption. */
static int deck_moves(void)
{
    PcCommandQueue *q = &data_ov002_022ce950;
    PcReactions *r = &data_ov002_022ce288.reactions;
    CHECK(func_ov002_0229cd44() == NULL);
    for (unsigned side = 0; side < 2; ++side)
    for (unsigned key = 0; key < 160; ++key)
    for (unsigned where = 0; where <= 80; ++where)
    for (unsigned show = 0; show < 2; ++show) {
        Ov002Player *player = &data_ov002_022cf16c.players[side];
        Ov002CardWord card = {.id = 4507, .index = key/2, .player = key&1};
        player->deckCount = 80;
        player->handCount = key%7;
        for (unsigned i = 0; i < 80; ++i) {
            player->deck[i] = card;
            player->deck[i].player ^= i != where;
        }
        q->count = 0;
        *r = (PcReactions){0};
        int found = show ? Ov002_AddDeckCardToHand(side, &card)
                         : Ov002_QueueMoveCopyDeckToHand(side, &card, 0);
        CHECK(found == (where < 80));
        CHECK(player->deckCount == 80 && player->handCount == key%7);
        if (!found) {
            CHECK(!q->count && !r->count);
            continue;
        }
        CHECK(q->count == 1+show && r->count == 1);
        PcCommand c = q->entries[0];
        CHECK(c.number == 63 && c.kind == (key<<6 | 26 | side));
        CHECK(c.id == ((key%7)<<6 | 22 | side) && !c.flags);
        CHECK(r->kind[0] == 26 && (r->value[0] & 2047) == (key | side<<9 | 1024));
        if (show) {
            c = q->entries[1];
            CHECK(c.number == (81 | side<<15) && c.kind == key && !c.id && !c.flags);
        }
    }
    return 0;
}

int main(void)
{
    CHECK(slots() == 0);
    CHECK(deck_moves() == 0);
    for (unsigned pass = 0; pass <= 4; ++pass) {
        for (unsigned id = 0; id <= 65535; ++id) {
            PcTrigger t = {.id = id, .mode = pass == 4 ? 2 : pass, .kind = pass == 4 ? 0x23 : 0};
            const PcEffect *e = func_ov002_02257464(&t);
            CHECK(func_ov002_02257c88(&t) == !!(e && e->start));
            CHECK(func_ov002_02257cdc(&t) == !!(e && e->choose));
            CHECK(func_ov002_02257d94(&t) == !!(e && e->resolve));
            if (pass == 3) CHECK(func_ov002_0225753c(id) == (e != NULL));
            if (e) printf("%u %u %u %u %u %u %u %u\n", pass, id, e->card, e->resolve,
                          e->fitsSlot, e->canActivate, e->start, e->choose);
        }
    }
    puts("done");
    return 0;
}
