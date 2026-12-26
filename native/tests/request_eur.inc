#include "request/request.h"
#include "battle/target.h"
#include "command_queue.h"
extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd744[];
extern int func_ov002_0227e784(int);
extern int func_ov002_0227edc4(u32, u32);
extern Ov002CardWord *func_ov002_021b004c(int);
extern char *Card_GetTypeName(int);
extern char *Card_GetAttributeName(int);

extern int func_ov002_0227f03c(int, int, int);
static int check_requests(void) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    PcCommandQueue saved = *q;
    PcListState old = data_ov002_022cdc78;
    REQUIRE(!*Card_GetTypeName(0) && !*Card_GetAttributeName(0));
    char buf[256], pair[256];
    pc_request_number(buf, "%d / %d", 2);
    pc_request_number(pair, buf, 5);
    REQUIRE(!strcmp(pair, "2 / 5"));
    for (int side = 0; side < 2; side++) {
        memset(d, 0, sizeof *d);
        int controller = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        d->requestPlayer = side;
        TargetFilter f = pc_battle_target_filter(7, 0x0226bad0);
        REQUIRE(pc_request_reference(f) == 0x0226bad0);
        REQUIRE(!pc_request_filter(9, 0x0226bad0));
        REQUIRE(f(1 - side, 11, 0) == 0x800 && !f(side, 11, 0) && !f(1 - side, 0, 0));
        REQUIRE(pc_battle_target_filter(9, 0x0226b2b8) == func_ov002_0226b2b8);
        data_ov002_022cd744[side] = controller;
        data_ov002_022cdc78.count = 2;
        data_ov002_022cdc88[0] = (Ov002CardWord){.id = 4007, .player = side};
        data_ov002_022cdc88[1] = (Ov002CardWord){.id = 4007, .player = 1 - side};
        func_ov002_021aff4c(0, 1);
        func_ov002_021aff4c(1, 0);
        REQUIRE(func_ov002_021b004c(1) == data_ov002_022cdc88);
        REQUIRE(func_ov002_0227e784(4007) == 1 && func_ov002_0227edc4(side, 4007) == -1);
        REQUIRE(func_ov002_0227edc4(1 - side, 4007) == 1);
        REQUIRE(func_ov002_0227f03c(side, 0, 0) == 1);
        func_ov002_021aff4c(1, 1);
        REQUIRE(func_ov002_0227f03c(side, 0, 0) == -1);
        func_ov002_021aff4c(0, 0);
        func_ov002_021aff4c(1, 0);
        for (int discard = 0; discard <= 1; discard++) {
            memset(q, 0, sizeof *q);
            memset(d, 0, sizeof *d);
            Ov002Player *player = &d->players[side];
            REQUIRE(func_ov002_0226b73c(side, 0, 1, discard) == 1);
            REQUIRE(!q->count && !d->requestState && !d->randomSeed);
            player->handCount = 1;
            player->hand[0] = (Ov002CardWord){.id = 4007, .index = 3, .player = side};
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard) && d->requestState == 1);
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard));
            REQUIRE(d->randomSeed == 0x269ec3 && d->replyValues[0] == 6 + side && !d->replyValues[1]);
            REQUIRE(q->count >= 3 && q->entries[0].number == (0x53 | (side << 15)));
            REQUIRE(q->entries[1].number == (41 | (side << 15)) && q->entries[1].kind == 11 &&
                    q->entries[1].id == 6 + side);
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard) && d->requestState == 2);
            REQUIRE(func_ov002_0226b73c(side, 0, 1, discard) == 1 && d->randomSeed == 0x269ec3);
        }
    }
    *q = saved;
    data_ov002_022cdc78 = old;
    puts("EUR request filters, AI list exclusions, hand commands and RNG for both players OK");
    return 0;
}
