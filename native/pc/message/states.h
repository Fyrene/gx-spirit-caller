#pragma once
#include "board_message.h"
#include "sound.h"
#include "life_hud.h"
#include <stddef.h>
_Static_assert(
    offsetof(BoardMessage, enabled) == 0xc48 + 8 && offsetof(BoardMessage, mode) == 0xc54 + 8 &&
        offsetof(BoardMessage, value) == 0xc58 + 8 && offsetof(BoardMessage, step) == 0xc60 + 8 &&
        offsetof(BoardMessage, timer) == 0xc64 + 8 && offsetof(BoardMessage, cooldown) == 0xcc8 + 8 &&
        offsetof(BoardMessage, pulse) == 0xcdc + 8 && offsetof(BoardMessage, pulseTarget) == 0xce0 + 8,
    "EUR message fields after two native pointers");
extern BoardEffect data_ov002_022d28fc[];
void *func_ov002_022bdb88(BoardEffect *, int, unsigned, int *, int *);
static inline int pc_effect_active(int id) {
    for (int i = 0; i < 16; i++)
        if (data_ov002_022d28fc[i].script && data_ov002_022d28fc[i].id == id)
            return 1;
    return 0;
}
int func_ov002_022b95cc(BoardMessage *);
int func_ov002_022bd1fc(BoardMessage *);
int func_ov002_022bd428(BoardMessage *);
int func_ov002_022bd5a4(BoardMessage *);
int func_ov002_022bd804(BoardMessage *);
int func_ov002_022bd940(BoardMessage *);
int func_ov002_022bc2b4(int);
int func_ov002_022bb6fc(BoardMessage *);
int func_ov002_022bb84c(BoardMessage *);
int func_ov002_022bb9d8(BoardMessage *);
int func_ov002_022bbb18(BoardMessage *);
int func_ov002_022bd080(BoardMessage *);
int func_ov002_022bd2c4(BoardMessage *);
int func_ov002_022baf44(BoardMessage *);
int func_ov002_022bb074(BoardMessage *);
int func_ov002_022bb294(BoardMessage *);
int func_ov002_022bb4b8(BoardMessage *);
int func_ov002_022bbe88(BoardMessage *);
int func_ov002_022bc0b8(BoardMessage *);
int func_ov002_022bade4(BoardMessage *);
int func_ov002_022bc798(BoardMessage *);
int func_ov002_022bccec(BoardMessage *);
int func_ov002_022bced8(BoardMessage *);
int func_ov002_022bca80(BoardMessage *);
int func_ov002_022bd9c0(BoardMessage *);
int func_ov002_022bc4fc(BoardMessage *);
int func_ov002_022b9544(BoardMessage *,int,int);
int func_ov002_022b9da4(BoardMessage *);
void func_ov002_022b595c(BoardMessage *);
