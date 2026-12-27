#pragma once
#include <stdint.h>
void SpriteList_Create(int flags);
void pc_take_sprite_list(int engine);
void pc_keep_sprite_lists(void);
void pc_release_sprite_lists(void);
void pc_drop_script_lists(void);
void SpriteList_Init(int which);
void SpriteList_Free(int which);
void SpriteList_Send(int which);
void SpriteList_Clear(int which);
void SpriteList_HideAll(int which);
void SpriteList_LinkEntry(int index, int slot, int which);
char *SpriteList_GetAffine(int which, int index);
