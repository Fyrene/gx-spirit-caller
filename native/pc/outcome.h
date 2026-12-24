#ifndef GX_PC_OUTCOME_H
#define GX_PC_OUTCOME_H
#include "duel.h"

int Card_HasSameName(int a, int b);
int Ov002_CountInHand(int player, int id);
int Ov002_CountMonsters(int player);
int func_ov002_021b025c(int player);
int func_ov002_021b02f0(int player);
int func_ov002_021b0388(int player);
int func_ov002_021b04c8(void);
void *func_ov002_021b3c10(int index, int id);
Ov002Node *func_ov002_021b3c5c(int index, int id, int kind);
int func_ov002_021b4054(int player, int slot, int id, int kind);
int func_ov002_021b4160(int player, int slot, int id, int kind);
#endif
