#include <nnsys/g2d.h>
typedef struct {
    int x, y;
} BoardPoint;
typedef struct {
    signed char active, pad, angle, view;
    short status, x, y;
    unsigned short flags;
    int key, fade;
} BoardNode;
typedef struct {
    BoardNode nodes[2];
    unsigned short flags;
    short count;
} BoardPile;
typedef struct {
    BoardNode cards[8];
    int side, count, base;
    int pad[4];
    unsigned bits[4];
} BoardHand;
_Static_assert(sizeof(BoardNode) == 20 && sizeof(BoardPile) == 44 && sizeof(BoardHand) == 204,
               "EUR board views");
extern int Ov002_GetCardPictureOffsets(void *, int *, int *);
extern void Ov002_AddCardToHandView(void *, void *);
extern void Ov002_RemoveCardFromHandView(void *, int);
extern void Ov002_GetPileBasePosition(BoardPoint *, int, int);
extern void Ov002_GetBoardPosition(BoardPoint *, char *, int, int, int);
extern void Ov002_DrawBoardCard(void *);
extern void Ov002_DrawPile(void *);
extern char data_ov002_022d1910[];
extern short gOv002_PictureIndexByArea[][3];
extern unsigned char gOv002_BoardOamManager[], host_oam[2048], host_io[8192];
extern int host_obj_shown[2];
static int check_board_graphics(void) {
    unsigned seen = 0;
    for (int kind = 0; kind < 16; kind++) {
        if (kind == 11)
            continue;
        unsigned short raw = kind << 1;
        memcpy(data_ov002_022d1910 + 0x90, &raw, 2);
        int x, y, k = gOv002_PictureIndexByArea[kind][0];
        CHECK(Ov002_GetCardPictureOffsets(NULL, &x, &y) &&
              x == (k == 1   ? 0x16000
                    : k == 2 ? 0x15000
                             : 0x17000) &&
              y == (k == 1   ? 0x1500
                    : k == 2 ? 0xeb00
                             : 0));
        if ((unsigned)k < 3)
            seen |= 1u << k;
    }
    CHECK(seen == 7);
    BoardHand hand = {.bits = {~0u, 0, 0, 0}};
    BoardNode node = {.active = 1, .x = 60, .y = 50, .key = 4007};
    Ov002_AddCardToHandView(&hand, &node);
    CHECK(hand.count == 1 && hand.cards[0].key == 4007 && !(hand.bits[0] & 1));
    Ov002_RemoveCardFromHandView(&hand, 0);
    CHECK(!hand.count && !hand.cards[0].active && hand.bits[0] == 0x7fffffff);
    struct {
        unsigned char prefix[0x280];
        BoardPile piles[2][4];
    } board = {0};
    for (int side = 0; side < 2; side++)
        for (int k = 12; k < 16; k++) {
            BoardPile *pile = &board.piles[side][k - 12];
            pile->flags = side | (k << 1);
            BoardPoint base, point;
            Ov002_GetPileBasePosition(&base, side, k);
            for (int count = 0; count <= 40; count += 10) {
                pile->count = count;
                Ov002_GetBoardPosition(&point, (char *)&board, side, k, 0);
                int flip = (k == 12) ^ (side == (gOv002_DuelInfo[1] ^ 1));
                CHECK(point.y == base.y - (count > 30 ? 3 : count / 10) &&
                      point.x == base.x + (count < 20 ? 0
                                           : flip     ? -1
                                                      : 1));
            }
        }
    NNS_G2dInitOamManagerModule();
    CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1));
    node.view = 4;
    Ov002_DrawBoardCard(&node);
    node.view = 0;
    Ov002_DrawBoardCard(&node);
    node.angle = 3;
    node.fade = 8;
    Ov002_DrawBoardCard(&node);
    Ov002_DrawPile(&board.piles[0][0]);
    NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
    CHECK(host_obj_shown[1] == 5);
    const unsigned char *oam = host_oam + 1024;
    CHECK(read32(oam) == 0x802c2022 && read32(oam + 8) == 0x802c2522);
    CHECK(read32(host_io + 0x1050) == 0x08083f40);
    CHECK(oam[16 + 4] == 0x6c && oam[24 + 4] == 0x70);
    puts("EUR board: hand insertion/removal, 40 pile positions, rotation, fade, digits and focus OK");
    return 0;
}
