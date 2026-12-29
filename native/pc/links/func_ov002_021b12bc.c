#include "game/ov002_duel.h"
extern int Card_IsMonster(int x);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern void Ov002_ActivateSelectedFieldCard(int a);
extern void Ov002_ActivateSelectedHandMonster(int arg);
extern void Ov002_StartSelectedFlipSummon(void);
extern void Ov002_PlaceSelectedSpellOrTrap(int a, int b, void *c);
extern void Ov002_ChangeSelectedBattlePosition(int a);
extern void Ov002_ChooseAreaAction(int a, int b, int c);
extern void Ov002_ConfirmSurrender(void);
extern int Ov002_StartSelectedSummon(int arg0, int arg1, int arg2);

void Ov002_DispatchSelectedAction(void) {
    int state = gOv002_Duel.selectedAction;
    switch (state) {
    case 8:
    case 9:
        Ov002_ChangeSelectedBattlePosition((unsigned short)state);
        return;
    case 5:
        Ov002_StartSelectedFlipSummon();
        return;
    case 6:
        Ov002_StartSelectedSummon(0, 0, 1);
        return;
    case 7:
        Ov002_PlaceSelectedSpellOrTrap(0, 0, 0);
        return;
    case 4:
        Ov002_StartSelectedSummon(1, 0, 1);
        return;
    case 2:
        Ov002_StartSelectedSummon(1, 1, 0);
        return;
    case 3: {
        int kind = gOv002_Duel.selectedArea;
        switch (kind) {
        case 11:
            if (Card_IsMonster(gOv002_Duel.selectedId)) {
                Ov002_ActivateSelectedHandMonster(0);
                return;
            }
            Ov002_PlaceSelectedSpellOrTrap(1, 0, 0);
            return;
        case 12:
        case 13:
        case 14:
        case 15:
            Ov002_ChooseAreaAction(0, gOv002_Duel.selectedPlayer, kind);
            return;
        default:
            Ov002_ActivateSelectedFieldCard(0);
            return;
        }
    }
    case 10:
        Ov002_ConfirmSurrender();
        return;
    case 1:
        Ov002_OpenCardList(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea - 11,
                           -1, gOv002_Duel.selectedArea);
        gOv002_Duel.selectionDone = 0;
        return;
    default:
        gOv002_Duel.selectionDone = 0;
        return;
    }
}
