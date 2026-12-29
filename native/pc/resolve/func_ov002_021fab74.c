#include "game/ov002_duel.h"

typedef struct { unsigned short opcode; unsigned short side:1; unsigned short slot:5; unsigned short rest:10; } Command;
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *Ov002_GetListCardByOrder(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_StartRemoveChosenGraveCards(Command *p, int unused1) {
    (void)unused1;
    u32 i;
    int n = 2;
    int op = p->opcode;
    if (op == 0x18f8) {
        n = gOv002_Duel.players[p->side & 1].slots[p->slot].counter;
    }
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_ShowPrompt(p->side, 0x56);
        gOv002_Chain.step++;
        return 0;
    case 1:
        if (n >= 32) n = 32;
        Ov002_OpenCardList(p->side, n + 6, op, 0);
        gOv002_Chain.step++;
        return 0;
    case 2:
        Ov002_BeginEventGroup();
        for (i = 0; i < (u32)gOv002_Duel.dialogResult; i++) {
            u32 *entry = Ov002_GetListCardByOrder(i + 1);
            Ov002_QueueRemoveFromPlayByGraveCopy(p->side, entry, 0);
        }
        Ov002_EndEventGroup();
        return 1;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartRemoveChosenGraveCards)
