#include "card_list.h"
#include "commands/screen.h"
extern unsigned short gOv002_CardListCards[];
extern unsigned short gOv002_CardListAreas[];
extern int gOv002_PlayerTypes[];
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_AiChooseOneListCard(int a, int b, int c);
extern int Ov002_AiChooseListCards(int arg0, int arg1, int arg2, int limit);
extern int Ov002_AiChooseListCardsWithAdjustedLimit(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_AiChooseDeclaredCardId(int player, int id);
extern void Ov002_ClearDuelBytes(void *dst, int size);

void Ov002_OpenCardList(int player, int phase, int card, int arg) {
    gOv002_CardList.player = player;
    gOv002_CardList.phase = phase;
    gOv002_CardList.index = 0;
    Ov002_ClearDuelBytes(gOv002_CardListCards, 0x200);
    Ov002_ClearDuelBytes(gOv002_CardListAreas, 0x100);
    Ov002_ListCards(player, card, arg);
    if (phase >= 6 && gOv002_PlayerTypes[player] == 1) {
        if (phase == 6 || phase == 0x4a) {
            Ov002_AiChooseOneListCard(player, card, arg);
        } else if (phase > 6 && phase <= 0x26) {
            Ov002_AiChooseListCards(player, card, arg, Ov002_GetListSelectionLimit());
        } else if (phase > 0x27 && phase <= 0x48) {
            Ov002_AiChooseListCardsWithAdjustedLimit(player, card, arg, Ov002_GetListSelectionLimit());
        } else if (phase >= 0x4b) {
            Ov002_AiChooseDeclaredCardId(player, card);
        }
    } else {
        Ov002_StartScreenCommand(0x32, player, phase, 0);
    }
}
