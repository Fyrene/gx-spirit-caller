#include "card_list.h"

extern int gOv002_AiState[];
extern int Ov002_ListCards(int player,int id,int arg);
extern int Ov002_AiPickListIndex(int player,int id,int arg);
extern int Ov002_CountSpellsAndTraps(int player);

int Ov002_AiChooseOneListCard(int a, int b, int c) {
    int r;
    if (Ov002_ListCards(a, b, c) == 0) return -1;
    gOv002_AiState[0] = a;
    r = Ov002_AiPickListIndex(a, b, c);
    if (r < 0) return -1;
    Ov002_SetChosenListIndex(r);
    Ov002_SetListSelectionOrder(r, 1);
    gOv002_Duel.dialogResult = 1;
    return r;
}

int Ov002_AiChooseListCards(int arg0, int arg1, int arg2, int limit) {
    int result = Ov002_ListCards(arg0, arg1, arg2);
    if (limit >= result)
        limit = result;
    gOv002_AiState[0] = arg0;
    int i;
    for (i = 0; i < limit; i++) {
        int v = Ov002_AiPickListIndex(arg0, arg1, arg2);
        if (v < 0)
            break;
        Ov002_SetChosenListIndex(v);
        Ov002_SetListSelectionOrder(v, i + 1);
    }
    gOv002_Duel.dialogResult = i;
    return i;
}

int Ov002_AiChooseListCardsWithAdjustedLimit(int arg0, int arg1, int arg2, int arg3) {
    int limit = arg3;
    int callResult = Ov002_ListCards(arg0, arg1, arg2);
    int counter;

    if (limit >= callResult)
        limit = callResult;

    gOv002_AiState[0] = arg0;

    if (arg1 == 0x18e0) {
        int r = Ov002_CountSpellsAndTraps(1 - arg0);
        if (limit >= r)
            limit = r;
    }

    if (limit == 0)
        limit = 1;

    counter = 0;
    if (limit > 0) {
        do {
            int result = Ov002_AiPickListIndex(arg0, arg1, arg2);
            if (result < 0)
                break;
            Ov002_SetChosenListIndex(result);
            Ov002_SetListSelectionOrder(result, counter + 1);
            counter++;
        } while (counter < limit);
    }

    gOv002_Duel.dialogResult = counter;
    return counter;
}
