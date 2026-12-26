#pragma once
#include "script-model.h"
int TextureVram_Init(unsigned short, unsigned short, unsigned, unsigned, unsigned);
int func_02010408(void *, Context *, int, int);
int func_0201083c(Context *);
int func_020109a8(Context *);
int func_02010a98(Context *);
int func_02010b08(void);
int func_0200c0e4(void);
int func_0200c2f8(void);
int func_0200c594(void);
void pc_move_resident_textures(void);
unsigned pc_pending_uploads(void);
