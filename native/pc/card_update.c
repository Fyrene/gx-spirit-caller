/* EUR 02024630. The interpreter owns the command cursor and all six
 * motion channels. The caller supplies the same pools as Script_UpdateAll. */
#include "card_model.h"
#include "script_command.h"
#include "script_data.h"
#include "script_request.h"
#include "model_instance.h"
#include "game/scene2d.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
extern int ScriptObject_ReadOperand(void *, int, int);
extern void *Script_GetSharedHandle(int);
extern int gTextureSizeTexels[8];

static int read_arg(PcScriptState *s, int mode, unsigned v) {
    return ScriptObject_ReadOperand(s, mode, (unsigned short)v);
}
static unsigned change(unsigned bits, int n, int value) {
    unsigned mask = n < 0 ? ~0u : n < 32 ? 1u << n : 0;
    return value ? bits | mask : bits & ~mask;
}
static void invalid_command(unsigned word, const char *reason) {
    fprintf(stderr, "Invalid card command %08x (%s)\n", word, reason);
    abort();
}
/* 0200c078/0200c284. Cache address and index separately from the last
 * override. The original shared memory word requests a VRAM refresh. */
static void transfer(Context *t, int palette, int index, unsigned value, int mode) {
    if (!t || (unsigned)index >= (unsigned)(palette ? t->model.f28 : t->model.f24))
        invalid_command(palette ? 0x68000000 : 0x67000000, "transfer index");
    unsigned prior;
    if (palette)
        prior = ((DestEntry_0200b2f4 *)t->model.f1c)[index].f8;
    else
        prior = ((Dst_0200b250 *)t->model.f18)[index].w18;
    if (prior == value || (mode == 1 && prior < value) || (mode == 2 && prior > value))
        return;
    if (palette) {
        t->addr2 = value;
        t->index2 = index;
        t->cached2 = 1;
    } else {
        t->addr = value;
        t->index = index;
        t->cached = 1;
    }
    unsigned dirty = 1;
    memcpy(&gSharedState.vramMovesPending, &dirty, sizeof dirty);
}
int pc_update_card(PcCardObject *o, const PcScriptPools *pools) {
    PcScriptState *s = &o->state;
    unsigned *start = s->pc;
    PcCardVector *v[] = {&o->position, &o->rotation, &o->scale, o->delta, o->delta + 1, o->delta + 2};
    PcCardPool *g = &gScriptModelPool;
    int stop = 0;
    while (!stop && !pc_run_command(s, pools)) {
        unsigned *p = s->pc, word = *p, op = word >> 24, mode = (word >> 16) & 255;
        int n, value;
        Context *t = o->target;
        PcCardShape shape;
        switch (op) {
        case 0x40:
        case 0x41:
            pc_load_shape_command(o);
            break;
        case 0x42:
        case 0x43:
            pc_load_card_command(o);
            break;
        case 0x44:
            if (o->flags & 4) {
                if (o->flags & 1024) {
                    Query q = {0, o, 3};
                    LoadQueue_CancelParts(&q);
                }
                Script_FreeModelMotions(o);
                s->pc++;
            } else if (t && t->active)
                stop = 1;
            else {
                Script_FreeModelResources(o);
                s->pc++;
            }
            break;
        case 0x45:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x58:
            n = op == 0x45 ? 1 : op == 0x58 ? 9 : (int)op - 0x4e;
            o->flags = change(o->flags, n, read_arg(s, mode, word) & 1);
            if (op == 0x56)
                o->attributes[3] = p[1];
            s->pc += op == 0x56 ? 2 : 1;
            break;
        case 0x46:
            o->position.x = (short)read_arg(s, mode, p[1]) * 16;
            o->position.y = (short)read_arg(s, mode, p[1] >> 16) * 16;
            o->position.z = (short)read_arg(s, mode, p[2]) * 16;
            o->axes[0].vector = o->position;
            s->pc += 3;
            break;
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b:
        case 0x4c:
            n = op - 0x47;
            if (n == 4)
                o->axes[n].mode = 1;
            stop = Script_RunMotionCommand(s, &o->axes[n], v[n]);
            break;
        case 0x4d:
            n = (short)read_arg(s, mode >> 4, word);
            if (!(o->flags & 4)) {
                if (n >= 0)
                    Object3d_AdjustPaletteBrightness(t, n, (short)read_arg(s, mode & 15, p[1]));
                else
                    Object3d_DiscardPaletteBackup(t);
            }
            s->pc += 2;
            break;
        case 0x4e:
            switch (mode & 15) {
            case 0:
                o->shape.texture = duel_command_ref(p + 1);
                if (p[1] && !o->shape.texture)
                    invalid_command(word, "texture reference");
                s->pc += 2;
                break;
            case 1:
                o->shape.texture = duel_path_ref(p + 1, read_arg(s, mode >> 4, word));
                s->pc += 2;
                break;
            case 2:
                o->shape.texture = Script_GetSharedHandle(read_arg(s, mode >> 4, word));
                s->pc++;
                break;
            default:
                invalid_command(word, "texture mode");
            }
            Script_QueueModelLoad(o);
            break;
        case 0x4f:
        case 0x50:
        case 0x62:
            if (!pc_decode_card_shape(p + 1, read_arg(s, mode, word), &shape))
                invalid_command(word, "shape");
            if (op == 0x4f)
                o->shape.vertices = shape.vertices;
            else if (op == 0x50)
                o->shape.uv = shape.uv;
            else {
                g->work.mode = shape.format;
                g->work.width = gTextureSizeTexels[shape.us];
                g->work.height = gTextureSizeTexels[shape.vs];
                g->work.values[5] = !(shape.texflags & 1);
            }
            s->pc += 2;
            break;
        case 0x57:
        case 0x59:
        case 0x5a:
        case 0x5b:
        case 0x5c:
        case 0x5d:
        case 0x65:
        case 0x66:
            n = (short)read_arg(s, mode >> 4, word);
            value = read_arg(s, mode & 15, p[1]);
            switch (op) {
            case 0x57:
                o->flags = (o->flags & 4095) | (change(o->flags >> 12, n, value) << 12);
                break;
            case 0x59:
                Object3d_SetNodeVisibilityMask(t, n, value);
                break;
            case 0x5a:
                Object3d_SetMaterialEnableMask(t, n, value);
                break;
            case 0x5b:
                Object3d_SetAlphaScaleMask(t, n, value);
                break;
            case 0x5c:
                Object3d_SetZeroAlphaMask(t, n, value);
                break;
            case 0x5d:
                if (!Object3d_SetMaterialLights(t, n, value))
                    invalid_command(word, "model parameter");
                break;
            default:
                o->parameters[op - 0x65] = change(o->parameters[op - 0x65], n, value);
                break;
            }
            s->pc += 2;
            break;
        case 0x5e:
            n = read_arg(s, mode, word);
            if (!(o->flags & 4)) {
                const unsigned *matrix = duel_command_ref(p + 1);
                if ((p[1] && !matrix) || !Object3d_SetTextureMatrixOverride(t, n, matrix))
                    invalid_command(word, "matrix");
            }
            s->pc += 2;
            break;
        case 0x5f:
            n = read_arg(s, mode & 15, p[1]);
            Script_SetAnimationModes(o, (unsigned short)word, p[1] >> 16, n);
            s->pc += 2;
            break;
        case 0x60: {
            PcCardInput info;
            n = read_arg(s, mode, p[1]);
            if (!pc_decode_card_track(p + 2, n, &info))
                invalid_command(word, "track");
            /* EUR consumes the request even if the replacement archive
             * cannot be mounted. The track provider owns its resources. */
            (void)Script_LoadModelAnimation(o, (signed char)(p[1] >> 24), (p[1] >> 16) & 255, &info);
            s->pc += 3;
            break;
        }
        case 0x61:
            Script_UnloadModelAnimation(o, (signed char)(word >> 8), word & 255);
            s->pc++;
            break;
        case 0x63:
        case 0x64:
            n = read_arg(s, mode, word);
            if (!(o->flags & 4)) {
                if (op == 0x63) {
                    Dst_0200b250 record = {.a = g->work.mode,
                                           .h4 = g->work.width,
                                           .h6 = g->work.height,
                                           .w1c = g->work.values[5]};
                    pc_override_texture(t, n, p[1], &record);
                } else
                    pc_override_palette(t, n, p[1]);
            }
            s->pc += 2;
            break;
        case 0x67:
        case 0x68:
            n = read_arg(s, mode, p[1] >> 16);
            if (!(o->flags & 4))
                transfer(t, op == 0x68, n, p[2], (unsigned short)p[1]);
            s->pc += 3;
            break;
        case 0x69: {
            int ranges[3];
            ranges[0] = read_arg(s, mode, p[1]);
            ranges[1] = read_arg(s, mode, p[1] >> 16);
            ranges[2] = read_arg(s, mode, p[2]);
            Script_SetModelRanges(ranges);
            s->pc += 3;
            break;
        }
        case 0x6a:
            o->attributes[1] = read_arg(s, mode, p[1]);
            o->attributes[2] = read_arg(s, mode, p[1] >> 16);
            s->pc += 2;
            break;
        case 0x6e:
            if (Script_IsModelBusy(o))
                stop = 1;
            else
                s->pc++;
            break;
        default:
            fprintf(stderr, "Unknown card script command %08x\n", word);
            abort();
        }
        if (s->pc != start)
            s->timer = 0;
    }
    if (o->flags & 1)
        for (int i = 0; i < 6; i++)
            if (o->axes[i].active)
                Script_UpdateMotion(s, &o->axes[i], v[i]);
    s->timer++;
    return 1;
}
