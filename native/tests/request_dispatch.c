/* Integration gate. Requires the complete command, display and link graph. */
#include "request/request.h"
#include "command_queue.h"
#include <stdio.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd744[];
#define REQUIRE(x)                                                                                     \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "request dispatcher line %d\n", __LINE__);                                 \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
int main(void) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    for (int side = 0; side < 2; side++) {
        memset(d, 0, sizeof *d);
        memset(q, 0, sizeof *q);
        int controller = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        d->requestPlayer = side;
        REQUIRE(!func_ov002_0226a928());
        d->requestKind = 18;
        d->requestActive = 1;
        d->requestValues[0] = 0x167a;
        d->players[side].lifePoints = 4000;
        d->players[1 - side].lifePoints = 8000;
        q->count = 1;
        REQUIRE(func_ov002_0226a928() && d->requestActive && d->replyValues[0] == 1);
        q->count = 0;
        REQUIRE(func_ov002_0226a928() && !d->requestActive && d->replyValues[0] == 1);
        d->players[side].lifePoints = 8000;
        d->requestActive = 1;
        REQUIRE(func_ov002_0226a928() && !d->requestActive && !d->replyValues[0]);
        d->requestKind = 21;
        d->requestActive = 1;
        d->requestValues[0] = 0x150f;
        d->requestValues[1] = 0x103;
        REQUIRE(func_ov002_0226a928() && d->requestState == 1 && d->requestActive);
        REQUIRE(q->count == 1 && q->entries[0].number == (0x5c | (side << 15)));
        REQUIRE(q->entries[0].flags == d->replyValues[0] && d->replyValues[0] < 8);
        REQUIRE(d->replyValues[1] == __builtin_popcount(d->replyValues[0]));
        data_ov002_022cd744[side] = controller;
    }
    return 0;
}
