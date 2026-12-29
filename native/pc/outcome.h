#ifndef GX_PC_OUTCOME_H
#define GX_PC_OUTCOME_H
#include "duel.h"

int Card_HasSameName(int a, int b);
int Ov002_CountInHand(int player, int id);
int Ov002_CountMonsters(int player);
int Ov002_HasExodiaInHand(int player);
int Ov002_HasCompleteDestinyBoard(int player);
int Ov002_EvaluatePlayerWinResult(int player);
int Ov002_DecideDuelWinner(void);
void *Ov002_FindEffectNode(int index, int id);
Ov002Node *Ov002_FindEffectNodeByKind(int index, int id, int kind);
int Ov002_SlotHasEffectKind(int player, int slot, int id, int kind);
int Ov002_GetSlotEffectValueByKind(int player, int slot, int id, int kind);
#endif
