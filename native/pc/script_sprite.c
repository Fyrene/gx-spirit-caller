#include "script_sprite.h"
#include "script_providers.h"
#include "resources.h"
#include "sprite_list.h"
#include <limits.h>
#include <string.h>

extern unsigned char host_io[8192];
extern void Layer_SetSpriteMapping(int, int);
extern void Sprite_DoNothing(void);
extern void Memory_Free(void *);
static PcScriptSprite *sprites;
static int capacity;
int Script_InitSpritePool(int count) {
    if (sprites || count < 0 || (size_t)count > INT_MAX / sizeof *sprites)
        return 0;
    if (count) {
        int bytes = count * sizeof *sprites;
        sprites = Memory_AllocForGroup(bytes, 4, 0);
        if (!sprites)
            return 0;
        memset(sprites, 0, bytes);
    }
    capacity = count;
    if (ScriptPlayer_GetOption(0)) {
        for (int i = 0; i < 2; i++) {
            unsigned char *display = host_io + 4096 * i;
            display[0] |= 16;
            display[2] = (display[2] & ~48u) | 32;
        }
        Layer_SetSpriteMapping(4, 2);
        Layer_SetSpriteMapping(9, 2);
        Sprite_DoNothing();
        pc_take_sprite_list(1);
        pc_take_sprite_list(2);
    }
    return 1;
}
void *Script_CreateSprite(const void *pc) {
    for (int i = 0; i < capacity; i++) {
        if (!sprites[i].state.pc) {
            sprites[i] = (PcScriptSprite){.state.pc = (unsigned *)pc};
            return sprites + i;
        }
    }
    return NULL;
}
int Script_UnloadSprite(PcScriptSprite *o) {
    pc_end_motion(&o->motion);
    if (o->palette) {
        Memory_FreeBlock(o->palette);
        o->palette = NULL;
    }
    o->active = 0;
    return 1;
}
int Script_UnloadAnimatedSprite(PcScriptSprite *o) {
    for (int i = 0; i < 24; i++) {
        if (o->animations[i])
            Memory_FreeBlock(o->animations[i]);
        o->animations[i] = NULL;
    }
    for (int i = 0; i < 2; i++) {
        if (o->files[i])
            Memory_Free(o->files[i]);
        o->files[i] = NULL;
    }
    return Script_UnloadSprite(o);
}
int Script_ReleaseSprite(void *arg) {
    PcScriptSprite *o = arg;
    if (!o->state.pc)
        return 0;
    if (o->single)
        Script_UnloadSprite(o);
    else
        Script_UnloadAnimatedSprite(o);
    o->state.pc = NULL;
    return 1;
}
int Script_FreeSpritePool(void) {
    for (int i = 0; i < capacity; i++)
        Script_ReleaseSprite(sprites + i);
    if (sprites)
        Memory_FreeBlock(sprites);
    sprites = NULL;
    capacity = 0;
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        pc_drop_script_lists();
    }
    return 1;
}
