#include "script_sprite.h"
#include "script_providers.h"
#include "script_command.h"
#include "script_data.h"
#include "resources.h"
#include <nitro/mi.h>
#include <stdlib.h>
#include <stdio.h>
extern void *Script_GetSharedHandle(int);
extern int ScriptObject_ReadOperand(void *, int, int);
static int read_arg(PcScriptState *s, unsigned mode, unsigned value) {
    return ScriptObject_ReadOperand(s, mode, (unsigned short)value);
}
static void load(PcScriptSprite *o, unsigned op, unsigned mode) {
    PcScriptState *s = &o->state;
    unsigned *p = s->pc;
    int index = read_arg(s, mode, p[0]);
    int animated = op >= 0x82;
    const unsigned *r = duel_sprite_at(p + 1, index, animated);
    if (!r) {
        fprintf(stderr, "Invalid sprite record %02x index %d\n", op, index);
        abort();
    }
    const unsigned *v = r + (animated ? 4 : 1);
    unsigned tile = v[1], palette = v[2];
    if (op == 0x81 || op == 0x83) {
        if (p[2] != 0x80000000u)
            tile += p[2];
        if (p[3] != 0x80000000u)
            palette += p[3];
    }
    PcMotionVector pos = {.x = (int)v[3], .y = (int)v[4], .z = (int)v[5]};
    if (animated) {
        PcObjSet set = {.picture = duel_sprite_path(r),
                        .colors = duel_sprite_path(r + 1),
                        .cells = duel_sprite_path(r + 2),
                        .animations = duel_sprite_path(r + 3),
                        .mode = v[0],
                        .count = v[0] >> 8,
                        .tile = tile,
                        .palette = palette,
                        .position = pos,
                        .flags = v[6]};
        Script_LoadAnimatedSprite(o, &set, op == 0x84 ? (short)p[2] : -1);
    } else {
        PcObjInput image = {.name = duel_sprite_path(r),
                            .mode = v[0],
                            .size = v[0] >> 8,
                            .tile = tile,
                            .palette = palette,
                            .position = pos,
                            .flags = v[6]};
        Script_ResetSprite(o, &image);
    }
    o->record = r;
    s->pc += op == 0x84 ? 3 : (op & 1) ? 4 : 2;
}

int Script_UpdateSprite(void *arg) {
    PcScriptSprite *o = arg;
    PcScriptState *s = &o->state;
    unsigned *start = s->pc;
    int stop = 0;
    while (!stop && !pc_run_command(s, &pc_script_pools)) {
        unsigned *p = s->pc, w = *p, op = w >> 24, mode = (w >> 16) & 255;
        switch (op) {
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
            load(o, op, mode);
            break;
        case 0x85:
            if (!o->record)
                abort();
            if (o->single) {
                if (p[1] != 0x80000000u)
                    o->image.tile = o->record[2] + p[1];
                if (p[2] != 0x80000000u)
                    o->image.palette = o->record[3] + p[2];
            } else {
                if (p[1] != 0x80000000u)
                    o->set.tile = o->record[5] + p[1];
                if (p[2] != 0x80000000u)
                    o->set.palette = o->record[6] + p[2];
            }
            s->pc += 3;
            break;
        case 0x86:
            if (o->busy) {
                Query q = {0, o, 0};
                LoadQueue_CancelParts(&q);
            }
            if (o->single)
                Script_UnloadSprite(o);
            else
                Script_UnloadAnimatedSprite(o);
            s->pc++;
            break;
        case 0x87:
            o->screen = read_arg(s, mode, w);
            s->pc++;
            break;
        case 0x88:
            o->visible = read_arg(s, mode, w);
            s->pc++;
            break;
        case 0x89:
            o->position.x = (short)read_arg(s, mode, p[1]) * 16;
            o->position.y = (short)read_arg(s, mode, p[1] >> 16) * 16;
            o->motion.vector = o->position;
            s->pc += 3;
            break;
        case 0x8a:
            stop = Script_RunMotionCommand(s, &o->motion, &o->position);
            break;
        case 0x8b:
            o->priority = read_arg(s, mode, p[1]);
            o->slot = read_arg(s, mode, p[1] >> 16);
            s->pc += 2;
            break;
        case 0x8c:
            o->blend = read_arg(s, mode, w);
            s->pc++;
            break;
        case 0x8d:
            o->wait = read_arg(s, mode, w);
            s->pc++;
            break;
        case 0x8e: {
            int index = (short)read_arg(s, mode >> 4, p[2]);
            int frame = read_arg(s, mode & 15, p[2] >> 16);
            Script_SetCellPlayback(o, (unsigned short)p[1], p[1] >> 16, index, frame);
            s->pc += 3;
            break;
        }
        case 0x8f: {
            int index = (short)read_arg(s, mode >> 4, w);
            Script_SetAnimationMask(o, index, read_arg(s, mode & 15, p[1]));
            s->pc += 2;
            break;
        }
        case 0x90:
            o->frame = read_arg(s, mode, w);
            s->pc++;
            break;
        case 0x4e: {
            const char *path;
            switch (mode & 15) {
            case 0:
                path = duel_sprite_path(p + 1);
                if (p[1] && !path)
                    abort();
                s->pc += 2;
                break;
            case 1:
                path = duel_path_ref(p + 1, read_arg(s, mode >> 4, w));
                s->pc += 2;
                break;
            case 2:
                path = Script_GetSharedHandle(read_arg(s, mode >> 4, w));
                s->pc++;
                break;
            default:
                abort();
            }
            if (o->single)
                o->image.name = path;
            else
                o->set.picture = path;
            Script_QueueSpriteLoad(o);
            break;
        }
        case 0x6b:
            s->pc += 4;
            break;
        case 0x6c: {
            if (o->busy) {
                stop = 1;
                break;
            }
            if (p[2] > 4096)
                abort();
            unsigned bytes = p[2] * 2;
            unsigned a = read_arg(s, mode, p[3]), b = read_arg(s, mode, p[3] >> 16),
                     c = read_arg(s, mode, p[4]);
            void *data = Memory_AllocForGroup(bytes, 4, 0);
            MIi_CpuClear16((unsigned short)(a | (b << 5) | (c << 10)), data, bytes);
            Script_UploadSpritePalette(o, data, (o->single ? o->image.palette : o->set.palette) + p[1], bytes);
            Memory_FreeBlock(data);
            s->pc += 5;
            break;
        }
        case 0x6d: {
            int a = read_arg(s, mode >> 4, p[1]), b = (short)read_arg(s, mode & 15, p[1] >> 16);
            Script_SetSpritePaletteTransition(o, a, b);
            s->pc += 2;
            break;
        }
        case 0x6e:
            if (o->busy)
                stop = 1;
            else
                s->pc++;
            break;
        default:
            fprintf(stderr, "Invalid OBJ command %08x\n", w);
            abort();
        }
        if (s->pc != start)
            s->timer = 0;
    }
    if (o->active && !o->single)
        Script_TickCellAnimations(o);
    if (o->active && o->motion.active)
        Script_UpdateMotion(s, &o->motion, &o->position);
    s->timer++;
    return 1;
}
