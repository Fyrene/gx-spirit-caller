#pragma once
#include "duel.h"

typedef struct {
    int player, phase, index, count;
} PcListState;
extern PcListState gOv002_CardList;
void Ov002_SetChosenListIndex(int index);
Ov002CardWord *Ov002_GetChosenListCard(void);
void Ov002_SetListSelectionOrder(int index,int value);
