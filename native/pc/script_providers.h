#pragma once
/* Native ABI of the original seven script families. Each creator takes
 * a decoded command pointer. Update/draw/release take the created object.
 * Kind zero uses the command interpreter directly and has no draw call. */
#include "card_pool.h"
int Script_InitCameraPool(int), Script_InitLightPool(int), Script_InitBackgroundPool(int), Script_InitSpritePool(int), Script_InitEffectPool(int);
int Script_ClearSharedObjects(void), Script_FreeCameraPool(void), Script_FreeLightPool(void), Script_FreeBackgroundPool(void),
    Script_FreeSpritePool(void), Script_FreeEffectPool(void);
int LoadQueue_Reset(void);
void *Script_CreateSharedObject(const void *), *Script_CreateCamera(const void *), *Script_CreateLightSet(const void *),
    *Script_CreateBackground(const void *), *Script_CreateSprite(const void *), *Script_CreateEffect(const void *);
int Script_ReleaseSharedObject(void *), Script_ReleaseCamera(void *), Script_ReleaseLightSet(void *), Script_ReleaseBackground(void *),
    Script_ReleaseSprite(void *), Script_ReleaseEffect(void *);
int Script_UpdateCamera(void *), Script_UpdateLights(void *), Script_UpdateModel(void *), Script_UpdateBackground(void *),
    Script_UpdateSprite(void *), Script_UpdateEffect(void *);
int Script_ApplyCamera(void *), Script_ApplyLights(void *), Script_DrawModel(void *), Script_DrawBackground(void *),
    Script_DrawSprite(void *), Script_ApplyEffect(void *);
