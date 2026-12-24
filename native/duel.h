#pragma once
#include "platform.h"
typedef struct { u16 colours[4096]; u32 blocks[1024]; u16 info[1024]; } Texture;
typedef struct {
    char magic[4];
    u16 field[3][N], enemy[96][40];
    u32 props[1460][2];
    char names[1460][96];
    Texture cards[1460];
} DuelAssets;
extern DuelAssets db;
int start_match(u32 seed,int actor);
void start_duel(u32 seed);
int duel_tick(Input p);
int duel_test(void);
void card_picture(int id,int x,int y,int size);
int duel_auto(void);
