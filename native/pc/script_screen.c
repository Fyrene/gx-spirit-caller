#include "script_screen.h"
#include "script_providers.h"
#include "script_command.h"
#include "resources.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
extern int ScriptObject_ReadOperand(void *, int, int);
extern void Blend_SetWeightsAndBrightness(unsigned short *, int, int, int, int, int);
extern unsigned char host_io[8192];
static PcScreenScript *entries;
static int capacity;
static unsigned short *reg(int screen, int offset) {
    return (unsigned short *)(host_io + screen * 4096 + offset);
}
/* 0202a998, 0202abdc and 0202acec. Preserve the other window and
 * unused control bits on both display engines. */
static void reset_windows(void) {
    for (int i = 0; i < 2; i++) {
        GXx_SetMasterBrightness_(reg(i, 0x6c), 0);
        *reg(i, 0) &= ~0xe000u;
        *reg(i, 0x48) = (*reg(i, 0x48) & ~0x3f3fu) | 0x2020;
        *reg(i, 0x4a) = (*reg(i, 0x4a) & ~0x3fu) | 0x20;
        *reg(i, 0x50) = 0;
    }
}
static void window_enable(PcScreenScript *o) {
    if ((unsigned)o->window >= 4)
        return;
    unsigned short *control = reg(o->window / 2, 0);
    unsigned mask = 0x2000u << (o->window & 1);
    if (o->active && o->visible)
        *control |= mask;
    else
        *control &= ~mask;
}
static void window_masks(PcScreenScript *o) {
    if ((unsigned)o->window >= 4)
        return;
    unsigned short *in = reg(o->window / 2, 0x48);
    unsigned shift = (o->window & 1) * 8;
    in[0] = (in[0] & ~(0x3fu << shift)) | (((unsigned short)o->inside | 0x20u) << shift);
    in[1] = (in[1] & ~0x3fu) | o->outside | 0x20;
}
static void window_mode(PcScreenScript *o, int visible) {
    o->mode = visible ? 2 : 0;
    o->visible = visible;
    window_enable(o);
    o->inside = o->outside = 0;
    window_masks(o);
}
int Script_InitEffectPool(int count) {
    if (entries || count <= 0 || (size_t)count > INT_MAX / sizeof *entries)
        return 0;
    int bytes = count * sizeof *entries;
    entries = Memory_AllocForGroup(bytes, _Alignof(PcScreenScript), 0);
    capacity = count;
    memset(entries, 0, bytes);
    reset_windows();
    return 1;
}
int Script_FreeEffectPool(void) {
    if (entries)
        Memory_FreeBlock(entries);
    entries = NULL;
    capacity = 0;
    reset_windows(); /* EUR 0202a268, including an already empty pool. */
    return 1;
}
void *Script_CreateEffect(const void *commands) {
    if (!commands)
        return NULL;
    for (int i = 0; i < capacity; i++)
        if (!entries[i].state.pc) {
            PcScreenScript *o = entries + i;
            *o = (PcScreenScript){.state.pc = (unsigned *)commands, .active = 1};
            o->s0.id = o->s1.id = o->s2.id = o->s3.id = -1;
            return o;
        }
    return NULL;
}
int Script_ReleaseEffect(void *ptr) {
    PcScreenScript *o = ptr;
    if (!o->state.pc)
        return 0;
    o->state.pc = NULL;
    pc_end_motion(&o->s0);
    pc_end_motion(&o->s1);
    pc_end_motion(&o->s2);
    pc_end_motion(&o->s3);
    o->active = 0;
    return 1;
}
int pc_update_screen(PcScreenScript *o, const PcScriptPools *pools) {
    unsigned *start = o->state.pc;
    int done = 0;
    while (!done && !pc_run_command(&o->state, pools)) {
        switch (*o->state.pc >> 24) {
        case 0xa0:
            o->mode = 1;
            if (Script_RunMotionCommand(&o->state, &o->s0, &o->v0))
                done = 1;
            break;
        case 0xa1:
            o->window =
                ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)*o->state.pc);
            window_mode(o, 1);
            o->state.pc++;
            break;
        case 0xa2:
            window_mode(o, 0);
            o->state.pc++;
            break;
        case 0xa3: {
            PcMotionVector *v1 = &o->v1;
            PcMotionVector *v2 = &o->v2;
            v1->x = (short)ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255,
                                                    (unsigned short)o->state.pc[1]) *
                    16;
            v1->y = (short)ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255,
                                                    (unsigned short)(o->state.pc[1] >> 16)) *
                    16;
            o->s1.vector = *v1;
            v2->x = (short)ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255,
                                                    (unsigned short)o->state.pc[2]) *
                    16;
            v2->y = (short)ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255,
                                                    (unsigned short)(o->state.pc[2] >> 16)) *
                    16;
            o->s2.vector = *v2;
            o->state.pc += 3;
            break;
        }
        case 0xa4:
            if (Script_RunMotionCommand(&o->state, &o->s1, &o->v1))
                done = 1;
            break;
        case 0xa5:
            if (Script_RunMotionCommand(&o->state, &o->s2, &o->v2))
                done = 1;
            break;
        case 0xa6:
            o->inside =
                ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)*o->state.pc);
            window_masks(o);
            o->state.pc++;
            break;
        case 0xa7:
            o->outside =
                ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)*o->state.pc);
            window_masks(o);
            o->state.pc++;
            break;
        case 0xa8:
            o->mode = 3;
            if (Script_RunMotionCommand(&o->state, &o->s3, &o->v3))
                done = 1;
            break;
        case 0xa9: {
            int a, b, c;
            a = ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)*o->state.pc);
            b = ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)o->state.pc[1]);
            c = ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255,
                                         (unsigned short)(o->state.pc[1] >> 16));
            o->engine = a;
            o->top = b;
            o->bottom = c;
            o->state.pc += 2;
            break;
        }
        case 0xaa:
            o->blend =
                ScriptObject_ReadOperand(o, (*o->state.pc >> 16) & 255, (unsigned short)*o->state.pc);
            o->state.pc++;
            break;
        default:
            abort();
        }
        if (o->state.pc != start)
            o->state.timer = 0;
    }
    if (o->active) {
        if (o->s0.active)
            Script_UpdateMotion(&o->state, &o->s0, &o->v0);
        if (o->s1.active)
            Script_UpdateMotion(&o->state, &o->s1, &o->v1);
        if (o->s2.active)
            Script_UpdateMotion(&o->state, &o->s2, &o->v2);
        if (o->s3.active)
            Script_UpdateMotion(&o->state, &o->s3, &o->v3);
    }
    o->state.timer++;
    return 1;
}
int Script_ApplyEffect(void *ptr) {
    PcScreenScript *o = ptr;
    if (!o->active)
        return 1;
    if (o->mode == 1) {
        GXx_SetMasterBrightness_(reg(0, 0x6c), o->v0.x >> 4);
        GXx_SetMasterBrightness_(reg(1, 0x6c), o->v0.y >> 4);
    } else if (o->mode == 2) {
        int x0 = o->v1.x >> 4, y0 = o->v1.y >> 4, x1 = o->v2.x >> 4, y1 = o->v2.y >> 4;
        if ((unsigned)o->window < 4) {
            unsigned short *window = reg(o->window / 2, 0x40 + 2 * (o->window & 1));
            window[0] = ((unsigned)x0 << 8) | (x1 & 255);
            window[2] = ((unsigned)y0 << 8) | (y1 & 255);
        }
        o->visible = !((x0 <= 0 && x1 >= 256) || x0 >= x1 || y0 >= y1);
        window_enable(o);
    } else if (o->mode == 3 && (unsigned)o->engine < 2) {
        unsigned short *p = reg(o->engine, 0x50);
        int c = o->v3.x >> 4, d = o->v3.y >> 4;
        if (!o->blend)
            G2x_SetBlendAlpha_(p, o->top, o->bottom, c, d);
        else if (o->blend == 1)
            Blend_SetWeightsAndBrightness(p, o->top, o->bottom, c, d, o->v3.z >> 4);
    }
    return 1;
}
