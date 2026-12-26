#include "card_model.h"
#include "model_instance.h"
#include "object_update.h"
#include "resources.h"
#include "script_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int Script_SetSharedValue(unsigned, unsigned);
extern int ScriptObject_ReadOperand(void *, int, int);

/* Each 44-byte source contains seven relocated words, not a sequence
 * of host pointers. Keep scalar words even when their bits resemble an
 * address in the original image. */
int pc_decode_card_input(const unsigned *operand, int index, PcCardInput *out) {
    const unsigned *p = duel_input_at(operand, index);
    if (!p || !out)
        return 0;
    PcCardInput v = {
        .file = duel_command_ref(p), .model = duel_command_ref(p + 1), .extra = (int)p[10]};
    if (!v.file || !v.model)
        return 0;
    for (int i = 0; i < 5; i++) {
        v.animations[i] = duel_command_ref(p + 2 + i);
        if (!!p[2 + i] != !!v.animations[i])
            return 0;
    }
    memcpy(&v.position, p + 7, sizeof v.position);
    *out = v;
    return 1;
}
static void *member(PcCardObject *o, const char *name, size_t *size) {
    char path[32];
    int n = snprintf(path, sizeof path, "ARC:/%s", name);
    if (n < 0 || (size_t)n >= sizeof path)
        return NULL;
    void *archive = o->resources[0];
    return duel_arc_member(archive, duel_block_length(archive), path, size);
}
static PcCardObject *related(int index) {
    PcCardObject *p = Script_FindObject(Script_GetCurrent(), 3, index);
    if (!p)
        abort();
    return p;
}
/* 0200add8 tests the heap, then 0200adbc loads from its high end. On
 * the host the checked allocation itself reserves the actual bytes. */
int func_02025fe4(PcCardObject *o, const PcCardInput *in, int id, int parent) {
    PcScriptState state = o->state;
    int a = o->parameters[0], b = o->parameters[1];
    *o = (PcCardObject){.state = state,
                        .parameters = {a, b},
                        .input = *in,
                        .position = in->position,
                        .scale = {.x = 4096, .y = 4096, .z = 4096},
                        .delta = {{.x = 0x1f0}},
                        .flags = 0xf023};
    for (int i = 0; i < 6; i++)
        o->axes[i].id = -1;
    if (id >= 0) {
        o->resources[0] = related(id)->resources[0];
        o->index = id;
        o->borrowed = 1;
    } else {
        o->resources[0] = duel_try_load(in->file, 4, 0);
        if (!o->resources[0]) {
            o->flags &= ~1u;
            Script_SetSharedValue(28, 1);
            return 0;
        }
        Script_SetSharedValue(28, 0);
    }
    size_t n;
    o->resources[3] = member(o, in->model, &n);
    if (!o->resources[3])
        return 0;
    gObject3dState.flags = a;
    gObject3dState.reserved = b;
    for (int i = 0; i < 5; i++) {
        if (in->animations[i]) {
            size_t bytes;
            if (!member(o, in->animations[i], &bytes)) {
                fprintf(stderr, "Missing animation %s in %s\n", in->animations[i], in->file);
                return 0;
            }
        }
    }
    Result *model = duel_model_open(o->resources[3], n);
    if (!model)
        return 0;
    Context *shared = parent >= 0 ? related(parent)->target : NULL;
    if (parent >= 0 && !shared)
        abort();
    const char *const *names = in->animations;
    void *data;
    if (names[3]) {
        data = member(o, names[3], &n);
        TrackDataA *anim = open_color(data, n);
        if (!anim)
            abort();
        o->animation |= 8;
        o->target = shared ? func_0200efe0(model, shared, anim, 1) : func_0200eef0(model, anim, 1);
        if (!o->target)
            abort();
        o->target->trackentriesA = func_0200bd20(anim->count);
        func_0200f4b4(o->target, 0, 0, 1);
        func_0200f4b4(o->target, 1, 0, 1);
    } else {
        o->target = shared ? func_0200ef60(model, shared) : func_0200eea8(model);
        if (!o->target)
            abort();
    }
    Task_InvokeLocked(model);
    Context *t = o->target;
    duel_retain(o->resources[0]);
    t->archive = o->resources[0];
    if (names[0]) {
        data = member(o, names[0], &n);
        t->f80 = open_pose(data, n);
        if (!t->f80)
            abort();
        o->animation |= 1;
        func_0200f044(t, 0, 0, 1);
        func_0200f044(t, 1, 0, 1);
    }
    if (names[1]) {
        data = member(o, names[1], &n);
        t->tiledata = open_material(data, n);
        if (!t->tiledata)
            abort();
        t->tileentries = func_0200bca8(t->tiledata->count);
        o->animation |= 2;
        func_0200f2ac(t, 0, 0, 1);
        func_0200f2ac(t, 1, 0, 1);
    }
    if (names[2]) {
        data = member(o, names[2], &n);
        t->animdata = open_texture(data, n);
        if (!t->animdata)
            abort();
        t->animentries = func_0200bce4(t->animdata->count);
        o->animation |= 4;
        func_0200f13c(t, 0, 0, 1);
        func_0200f13c(t, 1, 0, 1);
    }
    if (names[4]) {
        data = member(o, names[4], &n);
        t->trackdataB = open_visibility(data, n);
        if (!t->trackdataB)
            abort();
        t->trackentriesB = func_0200bd58(t->trackdataB->count);
        o->animation |= 16;
        func_0200f684(t, 0, 0, 1);
        func_0200f684(t, 1, 0, 1);
    }
    return 1;
}
/* 02024630 cases 42/43. On a failed file fit the script continues
 * with shared variable 28 set, just as it does on the original heap. */
int pc_load_card_command(PcCardObject *o) {
    unsigned *p = o->state.pc;
    unsigned op = *p >> 24;
    if (op != 0x42 && op != 0x43)
        return 0;
    int n = ScriptObject_ReadOperand(&o->state, (*p >> 16) & 255, (unsigned short)*p);
    PcCardInput in;
    if (!pc_decode_card_input(p + 1, n, &in))
        abort();
    int ok = op == 0x42 ? func_02025fe4(o, &in, -1, -1)
                        : func_02025fe4(o, &in, (short)p[2], (short)(p[2] >> 16));
    if (!ok && (o->flags & 1))
        abort();
    o->state.pc += op == 0x42 ? 2 : 3;
    return 1;
}
