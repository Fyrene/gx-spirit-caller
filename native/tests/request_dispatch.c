/* Integration gate. Requires the complete command, display and link graph. */
#include "request/request.h"
#include "command_queue.h"
#include <stdio.h>
#include <string.h>
extern PcCommandQueue gOv002_CommandQueue;
extern int gOv002_PlayerTypes[];
#define REQUIRE(x)                                                                                     \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "request dispatcher line %d\n", __LINE__);                                 \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
extern unsigned short gOv002_ActionMenu[];
extern void Ov002_RequestDialogClose(void *);
static int check_menu_close(void) {
    extern unsigned char gOv002_DuelScene[];
    int prev[4];
    memcpy(prev, gOv002_DuelScene + 0xc8, sizeof prev);
    for (int i = 0; i < 4; i++) {
        int menu[19] = {1, i == 1 ? 12 : i == 2 ? 32 : 7};
        int root[4] = {0, 0, 0, i == 3 ? 22 : 2};
        memcpy(gOv002_DuelScene + 0xc8, root, sizeof root);
        Ov002_RequestDialogClose(menu);
        memcpy(root, gOv002_DuelScene + 0xc8, sizeof root);
        REQUIRE(menu[17] == 1 && root[3] == (i == 0 ? 16 : i == 3 ? 22 : 2));
        REQUIRE(!gOv002_ActionMenu[0] && (gOv002_ActionMenu[1] & 62) == 62);
    }
    memcpy(gOv002_DuelScene + 0xc8, prev, sizeof prev);
    puts("EUR menu: four closure modes OK");
    return 0;
}
int main(void) {
    REQUIRE(!check_menu_close());
    Ov002Duel *d = &gOv002_Duel;
    PcCommandQueue *q = &gOv002_CommandQueue;
    for (int side = 0; side < 2; side++) {
        memset(d, 0, sizeof *d);
        memset(q, 0, sizeof *q);
        int controller = gOv002_PlayerTypes[side];
        gOv002_PlayerTypes[side] = 1;
        d->requestPlayer = side;
        REQUIRE(!Ov002_RunPlayerRequest());
        d->requestKind = 18;
        d->requestActive = 1;
        d->requestValues[0] = 0x167a;
        d->players[side].lifePoints = 4000;
        d->players[1 - side].lifePoints = 8000;
        q->count = 1;
        REQUIRE(Ov002_RunPlayerRequest() && d->requestActive && d->replyValues[0] == 1);
        q->count = 0;
        REQUIRE(Ov002_RunPlayerRequest() && !d->requestActive && d->replyValues[0] == 1);
        d->players[side].lifePoints = 8000;
        d->requestActive = 1;
        REQUIRE(Ov002_RunPlayerRequest() && !d->requestActive && !d->replyValues[0]);
        d->requestKind = 21;
        d->requestActive = 1;
        d->requestValues[0] = 0x150f;
        d->requestValues[1] = 0x103;
        REQUIRE(Ov002_RunPlayerRequest() && d->requestState == 1 && d->requestActive);
        REQUIRE(q->count == 1 && q->entries[0].number == (0x5c | (side << 15)));
        REQUIRE(q->entries[0].flags == d->replyValues[0] && d->replyValues[0] < 8);
        REQUIRE(d->replyValues[1] == __builtin_popcount(d->replyValues[0]));
        gOv002_PlayerTypes[side] = controller;
    }
    return 0;
}
