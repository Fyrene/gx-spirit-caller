#pragma once
#include "ov018_core.h"
#ifdef GX_PROTOTYPE
#include "ov014_core.h"
#endif
typedef struct {
    char magic[4];
    u16 bg[4][49152], part[32][49152];
    unsigned char font[256][12];
    char labels[7][32];
    u16 deck[48];
    char cards[40][80];
    u16 internal[3040];
} CharacterAssets;
extern CharacterAssets art;
typedef struct {
    u32 playTime,language;
    char pad[0x920];
    u32 chapter,part;
    char pad930[0x10c];
    unsigned char nameLanguage;
    char name[21];
    u16 level;
    u32 experience;
    u16 wifiLevel,unused;
    u32 wifiExperience,points,looks,clothesAndDisks,titles[2],spirits,newTitle;
    char tail[0x1b0c-0xa7c];
} Save;
extern Save data_02104f4c;

void PlayerTitle_Unlock(int);
