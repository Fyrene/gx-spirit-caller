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
static int decode_record(const unsigned *p, PcCardInput *out) {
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
int pc_decode_card_input(const unsigned *operand, int index, PcCardInput *out) {
    return decode_record(duel_input_at(operand, index), out);
}
int pc_decode_card_track(const unsigned *operand, int index, PcCardInput *out) {
    return decode_record(duel_track_at(operand, index), out);
}
static void *archive_member(void *archive, const char *name, size_t *size) {
    char path[32];
    int n = snprintf(path, sizeof path, "ARC:/%s", name);
    if (n < 0 || (size_t)n >= sizeof path)
        return NULL;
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
int Script_LoadModel(PcCardObject *o, const PcCardInput *in, int id, int parent) {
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
    o->resources[3] = archive_member(o->resources[0], in->model, &n);
    if (!o->resources[3])
        return 0;
    gObject3dState.flags = a;
    gObject3dState.reserved = b;
    for (int i = 0; i < 5; i++) {
        if (in->animations[i]) {
            size_t bytes;
            if (!archive_member(o->resources[0], in->animations[i], &bytes)) {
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
        data = archive_member(o->resources[0], names[3], &n);
        TrackDataA *anim = open_color(data, n);
        if (!anim)
            abort();
        o->animation |= 8;
        o->target = shared ? Object3d_CreateAnimatedChild(model, shared, anim, 1) : Object3d_CreateWithAnimation(model, anim, 1);
        if (!o->target)
            abort();
        o->target->trackentriesA = Object3d_AllocTextureStates(anim->count);
        Object3d_SetTextureFrameMode(o->target, 0, 0, 1);
        Object3d_SetTextureFrameMode(o->target, 1, 0, 1);
    } else {
        o->target = shared ? Object3d_CreateChild(model, shared) : Object3d_Create(model);
        if (!o->target)
            abort();
    }
    Memory_FreeBlock(model);
    Context *t = o->target;
    duel_retain(o->resources[0]);
    t->archive = o->resources[0];
    if (names[0]) {
        data = archive_member(o->resources[0], names[0], &n);
        t->f80 = open_pose(data, n);
        if (!t->f80)
            abort();
        o->animation |= 1;
        Object3d_SetNodeAnimationMode(t, 0, 0, 1);
        Object3d_SetNodeAnimationMode(t, 1, 0, 1);
    }
    if (names[1]) {
        data = archive_member(o->resources[0], names[1], &n);
        t->tiledata = open_material(data, n);
        if (!t->tiledata)
            abort();
        t->tileentries = Object3d_AllocColourStates(t->tiledata->count);
        o->animation |= 2;
        Object3d_SetColourAnimationMode(t, 0, 0, 1);
        Object3d_SetColourAnimationMode(t, 1, 0, 1);
    }
    if (names[2]) {
        data = archive_member(o->resources[0], names[2], &n);
        t->animdata = open_texture(data, n);
        if (!t->animdata)
            abort();
        t->animentries = Object3d_AllocMatrixStates(t->animdata->count);
        o->animation |= 4;
        Object3d_SetMatrixAnimationMode(t, 0, 0, 1);
        Object3d_SetMatrixAnimationMode(t, 1, 0, 1);
    }
    if (names[4]) {
        data = archive_member(o->resources[0], names[4], &n);
        t->trackdataB = open_visibility(data, n);
        if (!t->trackdataB)
            abort();
        t->trackentriesB = Object3d_AllocVisibilityStates(t->trackdataB->count);
        o->animation |= 16;
        Object3d_SetVisibilityFrameMode(t, 0, 0, 1);
        Object3d_SetVisibilityFrameMode(t, 1, 0, 1);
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
    if (!pc_decode_card_input(p + 1, n, &in)) {
        fprintf(stderr, "Invalid model command %08x table %08x index %d\n", *p, p[1], n);
        abort();
    }
    int ok = op == 0x42 ? Script_LoadModel(o, &in, -1, -1)
                        : Script_LoadModel(o, &in, (short)p[2], (short)(p[2] >> 16));
    if (!ok && (o->flags & 1)) {
        fprintf(stderr, "Model allocation failed for table %08x index %d\n", p[1], n);
        abort();
    }
    o->state.pc += op == 0x42 ? 2 : 3;
    return 1;
}

extern unsigned Script_GetFrame(void);
int Script_IsModelBusy(const PcCardObject *o) {
    if (o->flags & 4)
        return !!(o->flags & 1024);
    return o->target && o->target->active;
}
int pc_card_occluded(const PcCardObject *o) {
    if (!(o->flags & 256))
        return 0;
    short index = (short)o->attributes[3];
    return Script_IsModelBusy(index < 0 ? o : related(index));
}
int pc_card_polygon(const PcCardObject *o) {
    PcCardPool *g = &gScriptModelPool;
    if (o->attributes[1] == 1) {
        int id = g->ranges[1].first + (short)g->counter;
        if ((short)++g->counter >= g->ranges[1].count)
            g->counter = 0;
        return id;
    }
    return o->attributes[1] == 2 ? g->ranges[2].first + (short)o->attributes[2] : 0;
}
int Script_ApplyModelTransform(PcCardObject *o) {
    Context *p = o->target;
    p->x = o->position.x + o->delta[1].x;
    p->y = o->position.y + o->delta[1].y;
    p->z = o->position.z + o->delta[1].z;
    p->rx = (uint16_t)((unsigned)o->rotation.x << 4);
    p->ry = (uint16_t)((unsigned)o->rotation.y << 4);
    p->rz = (uint16_t)((unsigned)o->rotation.z << 4);
    p->sx = o->scale.x;
    p->sy = o->scale.y;
    p->sz = o->scale.z;
    p->f7c.b25 = !!(o->flags & 8);
    p->f7c.id = pc_card_polygon(o);
    p->f7c.b29 = !o->attributes[1];
    int alpha = o->delta[0].x >> 4;
    if (!(o->flags & 2) || pc_card_occluded(o))
        alpha = 0;
    if (alpha != 31)
        p->f7c.alpha = alpha;
    p->f60.b6 = alpha != 31;
    unsigned stamp = Script_GetFrame();
    int amount = o->delta[2].x >> 4;
    if (amount != (short)o->attributes[0]) {
        Object3d_AdjustPaletteBrightness(p, 0, amount);
        o->attributes[0] = amount;
    }
    o->parameters[2] = (int)stamp;
    p->f60.b13 = !!(o->flags & 32);
    if (p->f60.b13)
        p->colors[0] = 0x7fff;
    p->f7c.b30 = !!(o->flags & 64);
    p->f60.b8 = !!(o->flags & (128 | 16));
    p->f60.b4 = !!(o->flags & 512);
    p->f60.b17 = o->flags >> 12;
    p->f60.b7 = 1;
    p->f7c.mode = !!(o->flags & 16);
    return 1;
}

/* 0202695c dispatches five different animation contracts. */
void Script_SetAnimationModes(PcCardObject *o, int mode, unsigned flags, int value) {
    int flag = flags & 1;
    if ((unsigned)mode > 2)
        return;
    for (unsigned i = 0; i < 5; i++) {
        if (!(o->animation & (1u << i)))
            continue;
        for (int step = 0; step < (mode ? 1 : 2); step++) {
            int op = mode ? 5 : step ? 1 : 6;
            switch (i) {
            case 0:
                Object3d_SetNodeAnimationMode(o->target, op, value, flag);
                break;
            case 1:
                Object3d_SetColourAnimationMode(o->target, op, value, flag);
                break;
            case 2:
                Object3d_SetMatrixAnimationMode(o->target, op, value, flag);
                break;
            case 3:
                Object3d_SetTextureFrameMode(o->target, op, value, flag);
                break;
            case 4:
                Object3d_SetVisibilityFrameMode(o->target, op, value, flag);
                break;
            }
        }
    }
}
static void detach_track(Context *t, int texture) {
    void **owner = texture ? &t->texture_archive : &t->pose_archive;
    if (texture) {
        Object3d_FreeMatrixTracks(t->animdata);
        t->animdata = NULL;
    } else {
        Object3d_FreeNodeAnimation(t->f80);
        t->f80 = NULL;
    }
    if (*owner)
        Memory_FreeBlock(*owner);
    *owner = NULL;
}
/* Main 02026b38/02026d50. Two replaceable archive slots follow the
 * primary one. resources[3] is the model member, never an allocation. */
int Script_LoadModelAnimation(PcCardObject *o, int idx, unsigned flags, const PcCardInput *info) {
    if (idx < -1 || idx > 1)
        abort();
    void **slot = &o->resources[1 + idx];
    if (o->borrowed)
        *slot = related(o->index)->resources[1 + idx];
    else if (idx >= 0) {
        if (*slot)
            Memory_FreeBlock(*slot);
        *slot = duel_try_load(info->file, 4, 0);
    }
    if (!*slot)
        return 0;
    Context *t = o->target;
    size_t bytes;
    if ((flags & 1) && (!t->f80 || !(flags & 128))) {
        PoseData *replacement = NULL;
        if (info->animations[0]) {
            void *data = archive_member(*slot, info->animations[0], &bytes);
            if (!data || !(replacement = open_pose(data, bytes)))
                return 0;
            if ((size_t)replacement->track_count <
                duel_block_length(t->model.f08) / sizeof(ModelNode)) {
                Object3d_FreeNodeAnimation(replacement);
                return 0;
            }
        }
        if (t->f80) {
            detach_track(t, 0);
            o->animation &= ~1u;
        }
        if (info->animations[0]) {
            t->f80 = replacement;
            t->pose_archive = *slot;
            duel_retain(*slot);
            o->animation |= 1;
            Object3d_SetNodeAnimationMode(t, 0, 0, 1);
            Object3d_SetNodeAnimationMode(t, 1, 0, 1);
        }
    }
    if ((flags & 4) && (!t->animdata || !(flags & 128))) {
        if (t->animdata) {
            detach_track(t, 1);
            o->animation &= ~4u;
        }
        if (info->animations[2]) {
            void *data = archive_member(*slot, info->animations[2], &bytes);
            if (!data || !(t->animdata = open_texture(data, bytes)))
                return 0;
            if (t->animentries)
                Object3d_FreeMatrixStates(t->animentries);
            t->animentries = Object3d_AllocMatrixStates(t->animdata->count);
            t->texture_archive = *slot;
            duel_retain(*slot);
            o->animation |= 4;
            Object3d_SetMatrixAnimationMode(t, 0, 0, 1);
            Object3d_SetMatrixAnimationMode(t, 1, 0, 1);
        }
    }
    return 1;
}
int Script_UnloadModelAnimation(PcCardObject *o, int idx, unsigned flags) {
    if (idx < -1 || idx > 1)
        abort();
    void **slot = &(o->borrowed ? related(o->index) : o)->resources[1 + idx];
    if (!*slot)
        return 1;
    Context *t = o->target;
    if ((flags & 1) && t->f80)
        detach_track(t, 0);
    if ((flags & 4) && t->animdata)
        detach_track(t, 1);
    if (!o->borrowed && idx >= 0) {
        Memory_FreeBlock(*slot);
        *slot = NULL;
    }
    return 1;
}
