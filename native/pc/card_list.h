#pragma once
#include "duel.h"

typedef struct {
    int player, phase, index, count;
} PcListState;
extern PcListState data_ov002_022cdc78;
void func_ov002_021afb64(int index);
int *Ov002_GetChosenListCard(void);
void func_ov002_021aff4c(int index,int value);
