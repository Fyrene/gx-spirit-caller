#pragma once
#include "board_message.h"

/* EUR 022d28fc contains the sixteen script slots followed by one word.
 * Keep a single owner type across allocation, update and teardown. */
typedef struct {
    BoardEffect slots[16];
    int last;
} PcBoardEffects;
extern PcBoardEffects data_ov002_022d28fc;
void func_ov002_022bdb18(PcBoardEffects *owner);
void func_ov002_022bdd44(void *slot);
void *func_ov002_022bdb88(BoardEffect *slots, int id, unsigned flags, int *from, int *to);
