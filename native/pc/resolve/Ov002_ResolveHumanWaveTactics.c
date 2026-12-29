#include "game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0 : 1;
    u16 pad1 : 13;
    u16 bit14 : 1;
    u16 pad15 : 1;
    u16 pad4[2];
    u16 count;
} S021ff3bc;
struct State { char pad[0x5a8]; int state; int index; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern u32 *Ov002_GetListCardByOrder(int id);
extern int Ov002_CountSlotEffects(int arg0, int arg1, int arg2);
extern int Ov002_FindInDeck(int side, int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_DestroyDeckCard(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p, int unused1);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);

int Ov002_ResolveHumanWaveTactics(S021ff3bc *self, int arg1) {
    int n;
    S021ff3bc *p = self;
    u32 *entry;
    n = Ov002_CountSlotEffects(p->bit0, 11, p->w0);
    switch (gOv002_Chain.state) {
    case 128:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(p, arg1) == 0) return 0;
        if (Ov002_ListCards(p->bit0, p->w0, 0) == 0) {
            Ov002_ShowPrompt(p->bit0, 13);
            return 100;
        } else {
            Ov002_ShowPrompt(p->bit0, 48);
            return 127;
        }
    case 127:
        n = n < 32 ? n : 32;
        Ov002_OpenCardList(p->bit0, n + 6, p->w0, 0);
        return 126;
    case 126:
        gOv002_Chain.index = 0;
        n = gOv002_Duel.dialogResult;
        p->count = n;
        Ov002_BeginEventGroup();
        return 125;
    case 125:
        if (gOv002_Chain.index < p->count) {
            if (Ov002_CountFreeMonsterZones(p->bit0) != 0) {
                entry = Ov002_GetListCardByOrder(gOv002_Chain.index + 1);
                Ov002_StartSpecialSummonAskPosition(p->bit0, entry, 1, p->w0 << 16);
            } else {
                entry = Ov002_GetListCardByOrder(gOv002_Chain.index + 1);
                n = Ov002_FindInDeck(p->bit0, (((*Ov002_GetListCardByOrder(gOv002_Chain.index + 1) << 2) >> 24) * 2) + ((*entry << 18) >> 31));
                Ov002_DestroyDeckCard(p->bit0, n, 0);
            }
            gOv002_Chain.index++;
            return 125;
        }
        Ov002_EndEventGroup();
        return p->count < n ? 100 : 99;
    case 100:
        Ov002_RequestShowOtherDeck(1 - p->bit0);
        return 99;
    case 99:
        Ov002_QueueDeckShuffle(p->bit0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveHumanWaveTactics)
