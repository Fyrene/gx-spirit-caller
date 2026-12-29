#include "game/ov002_duel.h"

typedef struct {
    u32 low : 13;
    u32 side : 1;
    u32 middle : 8;
    u32 index : 8;
    u32 high : 2;
} Entry;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_RunAreaAction(int arg0, int arg1, int arg2, int arg3);

void Ov002_ChooseAreaAction(int unused, int player, int arg) {
    (void)unused;
    Entry *a, *b, *c;
    switch (gOv002_Duel.actionState) {
    case 0:
        Ov002_ShowPrompt(player, 0x114);
        gOv002_Duel.actionState++;
        break;
    case 1:
        Ov002_OpenCardList(player, 6, 0xfffe, arg);
        gOv002_Duel.actionState++;
        break;
    case 2:
        a = (Entry *)Ov002_GetChosenListCard();
        b = (Entry *)Ov002_GetChosenListCard();
        c = (Entry *)Ov002_GetChosenListCard();
        Ov002_RunAreaAction(player, arg, a->low, c->index * 2 + b->side);
        gOv002_Duel.selectionDone = 0;
        break;
    }
}
