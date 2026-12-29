#pragma once
#include "board_message.h"

/* EUR 022d28fc contains the sixteen script slots followed by one word.
 * Keep a single owner type across allocation, update and teardown. */
typedef struct {
    BoardEffect slots[16];
    int last;
} PcBoardEffects;
extern PcBoardEffects gOv002_SpriteEffects;
void Ov002_InitSpriteEffects(PcBoardEffects *owner);
void Ov002_ClearSpriteEffectSlot(void *slot);
void *Ov002_StartSpriteEffect(BoardEffect *slots, int id, unsigned flags, int *from, int *to);
