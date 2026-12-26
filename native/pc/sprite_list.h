#pragma once
#include <stdint.h>
typedef struct {
    uint32_t lo, hi;
    int16_t next, pad;
} PcSpriteNode;
void SpriteList_Create(int flags);
void SpriteList_Init(int which);
void SpriteList_Free(int which);
void SpriteList_Send(int which);
void SpriteList_Clear(int which);
void SpriteList_HideAll(int which);
void SpriteList_LinkEntry(int index, int slot, int which);
PcSpriteNode *SpriteList_Add(int which, int slot);
