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
extern int func_ov002_022b84c0(void *, int *, int *);
extern void func_ov002_0229da84(void *, void *);
extern void func_ov002_0229db44(void *, int);
extern void func_ov002_0229ea40(BoardPoint *, int, int);
extern void func_ov002_022a6e04(BoardPoint *, char *, int, int, int);
extern void func_ov002_0229d5c0(void *);
extern void func_ov002_0229e85c(void *);
extern char data_ov002_022d1910[];
extern short data_ov002_022cccc0[][3];
extern unsigned char data_ov002_022d0f98[], host_oam[2048], host_io[8192];
extern int host_obj_shown[2];
static int check_board_graphics(void) {
    unsigned seen = 0;
    for (int kind = 0; kind < 16; kind++) {
        if (kind == 11)
            continue;
        unsigned short raw = kind << 1;
        memcpy(data_ov002_022d1910 + 0x90, &raw, 2);
        int x, y, k = data_ov002_022cccc0[kind][0];
        CHECK(func_ov002_022b84c0(NULL, &x, &y) &&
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
    func_ov002_0229da84(&hand, &node);
    CHECK(hand.count == 1 && hand.cards[0].key == 4007 && !(hand.bits[0] & 1));
    func_ov002_0229db44(&hand, 0);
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
            func_ov002_0229ea40(&base, side, k);
            for (int count = 0; count <= 40; count += 10) {
                pile->count = count;
                func_ov002_022a6e04(&point, (char *)&board, side, k, 0);
                int flip = (k == 12) ^ (side == (data_ov002_022cd73c[1] ^ 1));
                CHECK(point.y == base.y - (count > 30 ? 3 : count / 10) &&
                      point.x == base.x + (count < 20 ? 0
                                           : flip     ? -1
                                                      : 1));
            }
        }
    NNS_G2dInitOamManagerModule();
    CHECK(NNS_G2dGetNewOamManagerInstance(data_ov002_022d0f98, 0, 128, 0, 32, 1));
    node.view = 4;
    func_ov002_0229d5c0(&node);
    node.view = 0;
    func_ov002_0229d5c0(&node);
    node.angle = 3;
    node.fade = 8;
    func_ov002_0229d5c0(&node);
    func_ov002_0229e85c(&board.piles[0][0]);
    NNS_G2dApplyOamManagerToHW(data_ov002_022d0f98);
    CHECK(host_obj_shown[1] == 5);
    const unsigned char *oam = host_oam + 1024;
    CHECK(read32(oam) == 0x802c2022 && read32(oam + 8) == 0x802c2522);
    CHECK(read32(host_io + 0x1050) == 0x08083f40);
    CHECK(oam[16 + 4] == 0x6c && oam[24 + 4] == 0x70);
    puts("EUR board: hand insertion/removal, 40 pile positions, rotation, fade, digits and focus OK");
    return 0;
}
