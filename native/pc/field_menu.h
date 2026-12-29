#pragma once
#include <stddef.h>

typedef struct {
    unsigned short entries[10];
    int count, active, selected, timer;
} PcFieldMarks;
typedef int (*PcMarkSound)(int, int, int, int);
typedef struct {
    unsigned char cards[2][20];
    unsigned short position;
    short count;
} PcFieldPile;
_Static_assert(sizeof(PcFieldPile) == 44, "EUR two pile previews and count");
/* Shared field state used by 0229ade0 and 022a8668. */
typedef struct {
    char zones[0x280];
    PcFieldPile piles[2][4];
    struct {
        char nodes[0xa4];
        int count, base;
        char tail[0x20];
    } hands[2];
    int timer;
    int missed;
    unsigned int angle, opponentAngle, mask[2];
    unsigned short cursor;
    unsigned short pad, pressed;
    char cursorTail[10];
    PcFieldMarks marks;
    unsigned short chain[16];
    int chainCount, chainTimer;
    char gap[0x2c];
    int first, second, phase, ticks, player, slot;
    int unk630, unk634;
} PcFieldMenu;
_Static_assert(offsetof(PcFieldMenu, phase) == 0x620 && offsetof(PcFieldMenu, unk634) == 0x634 &&
                   sizeof(PcFieldMenu) == 0x638,
               "field menu layout");
void Ov002_StartAttackArrow(PcFieldMenu *menu, int a, int b);
void Ov002_PhaseDisplayStub(PcFieldMenu *, int);
_Static_assert(offsetof(PcFieldMenu, cursor) == 0x590 && offsetof(PcFieldMenu, marks) == 0x5a0 &&
                   offsetof(PcFieldMenu, chain) == 0x5c4 && offsetof(PcFieldMenu, chainTimer) == 0x5e8,
               "field marks layout");
void Ov002_MarkTributeOrFusionMaterial(PcFieldMarks *, int, int, int, int);
void Ov002_ConsumeMaterialMark(PcFieldMarks *, int, int, int, int);
void pc_chain_mark_add(PcFieldMenu *, int, int, int, PcMarkSound);
void pc_chain_mark_remove(PcFieldMenu *, int, PcMarkSound);
void Ov002_AddChainLinkDisplay(PcFieldMenu *, int, int, int);
void Ov002_StartResolvingLinkDisplay(PcFieldMenu *, int);
void Ov002_LoadSelectionCursor(char *);
void Ov002_LoadOpponentWaitIcon(char *);
void Ov002_DrawAttackArrows(void *board);
_Static_assert(offsetof(PcFieldMenu, hands[1]) == 0x4ac && offsetof(PcFieldMenu, angle) == 0x580 &&
                   offsetof(PcFieldMenu, pressed) == 0x594,
               "field cursor layout");
void Ov002_DrawMaterialMarks(void *);
void Ov002_DrawBoardCursor(void *);
