#pragma once
#include "game/ov002_duel.h"
#include "game/ov002_core.h"
void func_ov002_02285984(void *backup, int player);
void func_ov002_022859b4(void *backup, int player);
int func_ov002_02285e28(int player, int flag);
void func_ov002_02286110(int player, int id, int count, u16 *entries, Ov002CardStats *out);
int func_ov002_022864d0(int player, int *out);
int func_ov002_02256150(Ov002Node *, void *);
int func_ov002_022561e0(void);
int func_ov002_0227d82c(unsigned player, int flag);
int func_ov002_02281a74(int player);
int func_ov002_02280d18(int, int, int, int, int);
void Ov002_QueueSendDeckTop(int, int, int, int);
