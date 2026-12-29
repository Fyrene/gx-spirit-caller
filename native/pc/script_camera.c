#include "script_camera.h"
#include "script_providers.h"
#include "script_command.h"
#include "resources.h"
#include <nitro/g3.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
extern int ScriptObject_ReadOperand(void *, int, int);
extern unsigned char host_io[8192];
extern void pc_reset_camera_banks(void);

static PcCameraScript *entries;
static int capacity;
int pc_allocate_cameras(int count) {
    if (entries || count <= 0 || (size_t)count > INT_MAX / sizeof *entries)
        return 0;
    int size = count * sizeof *entries;
    entries = Memory_AllocForGroup(size, _Alignof(PcCameraScript), 0);
    capacity = count;
    memset(entries, 0, size);
    return 1;
}
static void layers(PcCameraScript *o) {
    /* 02023eb8 keeps just BG0 when the second bit is off. */
    if (o->active && o->visible)
        host_io[1] |= 1;
    else
        host_io[1] &= ~0x1eu;
}
static void priority(PcCameraScript *o) {
    unsigned short control;
    memcpy(&control, host_io + 8, 2);
    control = (control & ~3) | o->priority;
    memcpy(host_io + 8, &control, 2);
}
static void clear_color(PcCameraScript *o) { G3X_SetClearColor(o->color, o->alpha, 0x7fff, 0x3f, 0); }
int Script_FreeCameraPool(void) {
    if (entries)
        Memory_FreeBlock(entries);
    entries = NULL;
    capacity = 0;
    host_io[1] &= ~1u;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    return 1;
}
void *Script_CreateCamera(const void *commands) {
    if (!commands)
        return NULL;
    for (int i = 0; i < capacity; i++)
        if (!entries[i].state.pc) {
            PcCameraScript *o = entries + i;
            *o = (PcCameraScript){.state.pc = (unsigned *)commands, .active = 1, .visible = 1};
            layers(o);
            priority(o);
            clear_color(o);
            o->move_eye.id = o->move_target.id = o->move_offset.id = -1;
            return o;
        }
    return NULL;
}
int Script_ReleaseCamera(void *entry) {
    PcCameraScript *o = entry;
    if (!o->state.pc)
        return 0;
    o->state.pc = NULL;
    pc_end_motion(&o->move_eye);
    pc_end_motion(&o->move_target);
    pc_end_motion(&o->move_offset);
    o->active = 0;
    return 1;
}
static int operand(PcCameraScript *o, unsigned value) {
    return ScriptObject_ReadOperand(&o->state, (*o->state.pc >> 16) & 255, (unsigned short)value);
}
static PcMotionVector position(PcCameraScript *o) {
    unsigned *p = o->state.pc;
    PcMotionVector v;
    v.x = (short)operand(o, p[1]) * 16;
    v.y = (short)operand(o, p[1] >> 16) * 16;
    v.z = (short)operand(o, p[2]) * 16;
    return v;
}
int pc_update_camera(PcCameraScript *o, const PcScriptPools *pools) {
    PcScriptState *s = &o->state;
    unsigned *start = s->pc;
    int stop = 0;
    while (!stop && !pc_run_command(s, pools)) {
        switch (*s->pc >> 24) {
        case 0x20:
            pc_reset_camera_banks();
            s->pc++;
            break;
        case 0x21:
            o->eye = (PcMotionVector){.y = 4096, .z = 4096};
            o->target = (PcMotionVector){0};
            o->up = (PcMotionVector){.y = 4096};
            s->pc++;
            break;
        case 0x22:
            o->move_eye.vector = o->eye = position(o);
            s->pc += 3;
            break;
        case 0x23:
            stop = Script_RunMotionCommand(s, &o->move_eye, &o->eye);
            break;
        case 0x24:
            o->move_target.vector = o->target = position(o);
            s->pc += 3;
            break;
        case 0x25:
            stop = Script_RunMotionCommand(s, &o->move_target, &o->target);
            break;
        case 0x26:
            o->move_offset.mode = 1;
            stop = Script_RunMotionCommand(s, &o->move_offset, &o->offset);
            break;
        case 0x27:
            o->visible = operand(o, *s->pc);
            layers(o);
            s->pc++;
            break;
        case 0x28:
            o->priority = operand(o, *s->pc);
            priority(o);
            s->pc++;
            break;
        case 0x29: {
            int a = operand(o, s->pc[1]);
            unsigned r = operand(o, s->pc[1] >> 16);
            unsigned g = operand(o, s->pc[2]);
            unsigned b = operand(o, s->pc[2] >> 16);
            o->alpha = a;
            o->color = r | (g << 5) | (b << 10);
            clear_color(o);
            s->pc += 3;
            break;
        }
        default:
            abort();
        }
        if (s->pc != start)
            s->timer = 0;
    }
    if (o->active) {
        if (o->move_eye.active)
            Script_UpdateMotion(s, &o->move_eye, &o->eye);
        if (o->move_target.active)
            Script_UpdateMotion(s, &o->move_target, &o->target);
        if (o->move_offset.active)
            Script_UpdateMotion(s, &o->move_offset, &o->offset);
    }
    s->timer++;
    return 1;
}
