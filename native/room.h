#pragma once
#include "platform.h"
typedef struct {
    char magic[4];
    u16 bg[7][N];
    unsigned char tiles[N/2],menu[4][N];
    char texts[22][128];
} RoomAssets;
extern RoomAssets room;
extern int has_save;
int room_tick(Input);
int load_slot(const char *path);
int save_slot(const char *path);
void resume_slot(void);
void restore_slot_data(void);
int room_selection(Input);
int room_picking(void);
