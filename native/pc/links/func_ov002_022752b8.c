#include "game/ov002_selection.h"

struct Card {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 kind : 6;
    u16 mode : 2;
    u16 flag : 1;
    u16 unused : 1;
    u16 low : 6;
    u16 value : 9;
    u16 high : 1;
    u16 pad;
    u32 a, b, c, extra;
};
#include "game/ov002_duel.h"
extern int gOv002_PlayerTypes[];
extern int Ov002_AskYesNo(int x);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountTributesForSummon(int side, int card, int mode);
extern int Ov002_CheckEffectActivation(struct Card *, struct Card *);
extern int Ov002_ChooseSummonTributes(void);
int Ov002_OfferThreeTributeSummon(void) {
    switch (gOv002_Selection.phase) {
    case 0:
    case 30:
        gOv002_Duel.dialogResult = 0;
        if (gOv002_Selection.option == 0 &&
            (gOv002_Selection.mode == 0 || Ov002_CountActiveCards(0x135d) != 0) &&
            Ov002_CountTributesForSummon(gOv002_Selection.player, gOv002_Selection.card, 1) >=
                3) {
            u16 id = gOv002_Selection.card;
            struct Card card = {0};
            card.player = gOv002_Selection.player;
            card.slot = 0;
            card.id = id;
            card.value = gOv002_Selection.index;
            card.mode = 1;
            if (Ov002_CheckEffectActivation(&card, 0) != 0) {
                if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                    gOv002_Duel.dialogResult = 1;
                else
                    Ov002_AskYesNo(0x123);
            }
        }
        gOv002_Selection.count = 0;
        gOv002_Selection.phase = 1;
        return 0;
    case 1:
        if (gOv002_Duel.dialogResult != 0)
            gOv002_Selection.phase = 31;
        else
            gOv002_Selection.phase = 0;
        break;
    }
    return Ov002_ChooseSummonTributes();
}
