#include "script_sprite.h"
#include "script_providers.h"
#include "resources.h"
#include "sprite_list.h"
#include <limits.h>
#include <string.h>

extern unsigned char host_io[8192];
extern void Layer_SetSpriteMapping(int, int);
extern void func_0201e7e0(void);
extern void Task_Invoke(void *);
static PcScriptSprite *sprites;
static int capacity;
int func_020285bc(int count) {
    if (sprites || count < 0 || (size_t)count > INT_MAX / sizeof *sprites)
        return 0;
    if (count) {
        int bytes = count * sizeof *sprites;
        sprites = Task_PostLocked(bytes, 4, 0);
        if (!sprites)
            return 0;
        memset(sprites, 0, bytes);
    }
    capacity = count;
    if (func_020211a4(0)) {
        for (int i = 0; i < 2; i++) {
            unsigned char *display = host_io + 4096 * i;
            display[0] |= 16;
            display[2] = (display[2] & ~48u) | 32;
        }
        Layer_SetSpriteMapping(4, 2);
        Layer_SetSpriteMapping(9, 2);
        func_0201e7e0();
        pc_take_sprite_list(1);
        pc_take_sprite_list(2);
    }
    return 1;
}
void *func_02028790(const void *pc) {
    for (int i = 0; i < capacity; i++) {
        if (!sprites[i].state.pc) {
            sprites[i] = (PcScriptSprite){.state.pc = (unsigned *)pc};
            return sprites + i;
        }
    }
    return NULL;
}
int func_02029458(PcScriptSprite *o) {
    pc_end_motion(&o->motion);
    if (o->palette) {
        Task_InvokeLocked(o->palette);
        o->palette = NULL;
    }
    o->active = 0;
    return 1;
}
int func_020298f8(PcScriptSprite *o) {
    for (int i = 0; i < 24; i++) {
        if (o->animations[i])
            Task_InvokeLocked(o->animations[i]);
        o->animations[i] = NULL;
    }
    for (int i = 0; i < 2; i++) {
        if (o->files[i])
            Task_Invoke(o->files[i]);
        o->files[i] = NULL;
    }
    return func_02029458(o);
}
int func_02028804(void *arg) {
    PcScriptSprite *o = arg;
    if (!o->state.pc)
        return 0;
    if (o->single)
        func_02029458(o);
    else
        func_020298f8(o);
    o->state.pc = NULL;
    return 1;
}
int func_020286a0(void) {
    for (int i = 0; i < capacity; i++)
        func_02028804(sprites + i);
    if (sprites)
        Task_InvokeLocked(sprites);
    sprites = NULL;
    capacity = 0;
    if (func_020211a4(0)) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Free(1);
        SpriteList_Free(2);
    }
    return 1;
}
