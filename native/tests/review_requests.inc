/* Observe the original and native callers at the same provider boundary.
 * Only the prefix can be consumed here. CanMoveSlotByEffect always passes
 * check=0 to 021c2084, so it cannot call 021b59b0 for a longer record. */
#define Ov002_MoveSlotsByEffect observe_pc
#include "../pc/links/move.c"
#undef Ov002_MoveSlotsByEffect
#define Ov002_MoveSlotsByEffect observe_q
#define Ov002_RemoveOwnSlotFromPlay eur_q
#include "../../src/overlay002/Ov002_RemoveOwnSlotFromPlay.c"
#undef Ov002_RemoveOwnSlotFromPlay
#undef Ov002_MoveSlotsByEffect
#define Ov002_MoveSlotsByEffect observe_11
#define Ov002_ReturnSlotToHandByCardId eur_11
#include "../../src/overlay002/Ov002_ReturnSlotToHandByCardId.c"
#undef Ov002_ReturnSlotToHandByCardId
#undef Ov002_MoveSlotsByEffect
#define Req Request13
#define Ov002_MoveSlotsByEffect observe_13
#define Ov002_ReturnSlotToDeckByCardId eur_13
#include "../../src/overlay002/Ov002_ReturnSlotToDeckByCardId.c"
#undef Ov002_ReturnSlotToDeckByCardId
#undef Ov002_MoveSlotsByEffect
#undef Req

typedef struct {
    u16 prefix[3];
    u32 mask;
    int command, flags, calls;
} Observation;
static Observation event;
static int reply;
static int record(const void *p, u32 mask, int command, int flags) {
    memcpy(event.prefix, p, 6);
    event.mask = mask;
    event.command = command;
    event.flags = flags;
    event.calls++;
    return reply;
}
u32 observe_pc(Card021c1e44 *p, u32 mask, int c, int f) { return record(p, mask, c, f); }
int observe_q(struct Q *p, int mask, int c, int f) { return record(p, mask, c, f); }
int observe_11(Req *p, u32 mask, int c, int f) { return record(p, mask, c, f); }
int observe_13(Request13 *p, u32 mask, int c, int f) { return record(p, mask, c, f); }

static int requests(void) {
    int count = 0;
    for (int p = 0; p < 2; ++p) for (int s = 0; s < 12; ++s)
    for (int q = 0; q < 2; ++q) for (int c = 11; c <= 15; c += 2)
    for (int i = 0; i < 4; ++i) {
        u32 bit = 1u << (p * 16 + s);
        reply = (i & 1 ? bit : 0) | (i & 2 ? bit << 1 : 0);
        for (int id = 0; id <= 65535; ++id) {
            event.calls = 0;
            int a = c == 11 ? eur_11(p,s,q,id) : c == 13 ? eur_13(p,s,q,id) : eur_q(p,s,id);
            Observation original = event;
            event.calls = 0;
            int b = c == 11 ? Ov002_ReturnSlotToHandByCardId(p,s,q,id) :
                    c == 13 ? Ov002_ReturnSlotToDeckByCardId(p,s,q,id) : Ov002_RemoveOwnSlotFromPlay(p,s,id);
            if (a != b || a != (i & 1) || original.calls != 1 || event.calls != 1 ||
                original.command != event.command || original.mask != event.mask ||
                original.flags != event.flags || memcmp(original.prefix, event.prefix, 6)) return 10;
            ++count;
        }
    }
    printf("%d request pairs, actions 11/13/15\n", count);
    return 0;
}
