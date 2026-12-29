#include "list_owner.h"
#include "game/ov002_duel.h"
extern void Ov002_ShowPrompt(int, int);
extern void Ov002_OpenCardList(int, int, int, int);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_ReturnGraveCardToHandOrExtra(void *, int, int *);
extern void Ov002_AddPlayerEffect(int, int, int, int);
extern int Ov002_ListCards(int, int, int);

int Ov002_ResolveReturnOfTheDoomed(PcTrigger *arg0) {
    if (gOv002_Duel.phase != 5) {
        if (arg0->flag2) {
            return 0;
        }
        Ov002_AddPlayerEffect(arg0->side, arg0->id, 1, 0);
        return 0;
    }
    switch (gOv002_Chain.result) {
    case 0x80:
        if (Ov002_ListCards(arg0->side, arg0->id, 0) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(arg0->side, 0x4D);
        return 0x7F;
    case 0x7F:
        Ov002_OpenCardList(arg0->side, 6, arg0->id, 0);
        return 0x7E;
    case 0x7E:
        Ov002_ReturnGraveCardToHandOrExtra(arg0, arg0->side, Ov002_GetChosenListCard());
        return 0x78;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReturnOfTheDoomed)
