#pragma once
#include "game/scene2d.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* EUR aliases relative to gSave (02104f4c). The overlay labels at
 * 0210593c and 0210674c name interior bytes, never separate stores. */
_Static_assert(offsetof(Save, level) == 0x9f0 + 0x62, "school level");
_Static_assert(offsetof(Save, spiritStates[2].level) == 0x9f0 + 0xa0, "delivery bonus");
_Static_assert(offsetof(Save, spiritStates[13].level) == 0x9f0 + 0xf8, "rarity bonus");
_Static_assert(offsetof(Save, shopFlags) == 0x1800 + 0x5c, "sales counter");
_Static_assert(offsetof(Save, packs) == 0x156c && sizeof(SavedPack) == 28, "pack inventory");
_Static_assert(offsetof(Save, system.chapter) == 0x938 - 16 && offsetof(Save, looks) == 0xa74 - 16,
               "gSaveState precedes the player image by 16 bytes");
_Static_assert(offsetof(SharedState, frame) == 0x38 && sizeof(gSharedState.frame) == 4,
               "frame is a scalar seed");

void Runtime_SetRandomSeed(u32 seed);
int rand(void);
u16 SysWork_GetDay(void);
unsigned SysWork_GetTime(void);
void SysWork_SetTime(unsigned);
void SysWork_StartNewDay(void);
void Pack_UpdateState(int);
void Pack_DrawRarities(int);
unsigned PackShop_GetPacksOnSale(void);
void PackShop_SellSome(void);
void PackShop_PlanDelivery(void);
void PackShop_TakeDelivery(void);
