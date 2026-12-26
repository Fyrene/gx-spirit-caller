#pragma once
extern unsigned char host_io[0x2000];
#undef REG_DISPCNT
#define REG_DISPCNT (*(volatile u32 *)(host_io+0))
#undef REG_BG0CNT
#define REG_BG0CNT (*(volatile u16 *)(host_io+8))
#undef REG_BG1CNT
#define REG_BG1CNT (*(volatile u16 *)(host_io+10))
#undef REG_BG2CNT
#define REG_BG2CNT (*(volatile u16 *)(host_io+12))
#undef REG_BG3CNT
#define REG_BG3CNT (*(volatile u16 *)(host_io+14))
#undef REG_BG0OFS
#define REG_BG0OFS (*(volatile u32 *)(host_io+16))
#undef REG_BG1OFS
#define REG_BG1OFS (*(volatile u32 *)(host_io+20))
#undef REG_BG2OFS
#define REG_BG2OFS (*(volatile u32 *)(host_io+24))
#undef REG_BG3OFS
#define REG_BG3OFS (*(volatile u32 *)(host_io+28))
#undef REG_WIN0H
#define REG_WIN0H (*(volatile u16 *)(host_io+64))
#undef REG_WIN0V
#define REG_WIN0V (*(volatile u16 *)(host_io+68))
#undef REG_WININ
#define REG_WININ (*(volatile u16 *)(host_io+72))
#undef REG_WINOUT
#define REG_WINOUT (*(volatile u16 *)(host_io+74))
#undef REG_MOSAIC_BG
#define REG_MOSAIC_BG (*(volatile u8 *)(host_io+76))
#undef REG_MOSAIC_OBJ
#define REG_MOSAIC_OBJ (*(volatile u8 *)(host_io+77))
#undef REG_BLDCNT
#define REG_BLDCNT (*(volatile u16 *)(host_io+80))
#undef REG_MASTER_BRIGHT
#define REG_MASTER_BRIGHT ((u16 *)(host_io+108))
#undef REG_POWCNT1
#define REG_POWCNT1 (*(volatile u16 *)(host_io+772))
#undef REG_DB_DISPCNT
#define REG_DB_DISPCNT (*(volatile u32 *)(host_io+4096))
#undef REG_DB_BG0CNT
#define REG_DB_BG0CNT (*(volatile u16 *)(host_io+4104))
#undef REG_DB_BG1CNT
#define REG_DB_BG1CNT (*(volatile u16 *)(host_io+4106))
#undef REG_DB_BG2CNT
#define REG_DB_BG2CNT (*(volatile u16 *)(host_io+4108))
#undef REG_DB_BG3CNT
#define REG_DB_BG3CNT (*(volatile u16 *)(host_io+4110))
#undef REG_DB_BG0OFS
#define REG_DB_BG0OFS (*(volatile u32 *)(host_io+4112))
#undef REG_DB_BG1OFS
#define REG_DB_BG1OFS (*(volatile u32 *)(host_io+4116))
#undef REG_DB_BG2OFS
#define REG_DB_BG2OFS (*(volatile u32 *)(host_io+4120))
#undef REG_DB_BG3OFS
#define REG_DB_BG3OFS (*(volatile u32 *)(host_io+4124))
#undef REG_DB_WIN0H
#define REG_DB_WIN0H (*(volatile u16 *)(host_io+4160))
#undef REG_DB_WIN0V
#define REG_DB_WIN0V (*(volatile u16 *)(host_io+4164))
#undef REG_DB_WININ
#define REG_DB_WININ (*(volatile u16 *)(host_io+4168))
#undef REG_DB_WINOUT
#define REG_DB_WINOUT (*(volatile u16 *)(host_io+4170))
#undef REG_DB_MOSAIC_BG
#define REG_DB_MOSAIC_BG (*(volatile u8 *)(host_io+4172))
#undef REG_DB_MOSAIC_OBJ
#define REG_DB_MOSAIC_OBJ (*(volatile u8 *)(host_io+4173))
#undef REG_DB_BLDCNT
#define REG_DB_BLDCNT (*(volatile u16 *)(host_io+4176))
#undef REG_DB_MASTER_BRIGHT
#define REG_DB_MASTER_BRIGHT ((u16 *)(host_io+4204))
#undef REG_DISP3DCNT
#define REG_DISP3DCNT (*(volatile u16 *)(host_io+96))
#undef REG_SWAP_BUFFERS
#define REG_SWAP_BUFFERS (*(volatile u32 *)(host_io+1344))
#undef REG_VIEWPORT
#define REG_VIEWPORT (*(volatile u32 *)(host_io+1408))
#define REG_WIN1H (*(volatile u16 *)(host_io+0x42))
#define REG_WIN1V (*(volatile u16 *)(host_io+0x46))
#define REG_BLDALPHA (*(volatile u16 *)(host_io+0x52))
#define REG_DB_WIN1H (*(volatile u16 *)(host_io+0x1042))
#define REG_DB_WIN1V (*(volatile u16 *)(host_io+0x1046))
#define REG_DB_BLDALPHA (*(volatile u16 *)(host_io+0x1052))

/* Host backing for 2D scene memory after game/scene2d.h. */
#include "bg_banks.h"
extern unsigned char host_oam[2048], host_palette[2048];
#undef MAIN_OAM
#undef SUB_OAM
#undef ALL_VRAM
#undef OBJ_TILES
#undef SUB_OBJ_TILES
#undef BG_PALETTE
#undef OBJ_PALETTE
#undef DB_BG_PALETTE
#undef DB_OBJ_PALETTE
#define MAIN_OAM host_oam
#define SUB_OAM (host_oam + 0x400)
#define ALL_VRAM host_vram
#define OBJ_TILES host_obj_tiles[0]
#define SUB_OBJ_TILES host_obj_tiles[1]
#define BG_PALETTE(n) ((u16 *)(host_palette + (n) * PALETTE_SIZE))
#define OBJ_PALETTE(n) ((u16 *)(host_palette + 0x200 + (n) * PALETTE_SIZE))
#define DB_BG_PALETTE(n) ((u16 *)(host_palette + 0x400 + (n) * PALETTE_SIZE))
#define DB_OBJ_PALETTE(n) ((u16 *)(host_palette + 0x600 + (n) * PALETTE_SIZE))
