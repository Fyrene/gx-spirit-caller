/* Main 02025678..02025fd0. Both immediate geometry and model display
 * lists share the same GX stream consumer. Pointers never enter the stream. */
#include "card_model.h"
#include "script_camera.h"
#include "script_data.h"
#include "script_providers.h"
#include "script_request.h"
#include "model_instance.h"
#include <string.h>
#include <stdlib.h>
extern unsigned gTextureSizeTexels[8];
extern int gGxDmaChannel;
extern unsigned char host_io[8192];
extern int ScriptObject_ReadOperand(void *, int, int);

_Static_assert(sizeof(PcCardVertex) == 6 && sizeof(PcCardUV) == 4, "EUR geometry");
int pc_decode_card_shape(const unsigned *operand, int n, PcCardShape *out) {
    const unsigned *cfg = duel_config_at(operand, n);
    if (!cfg || !out)
        return 0;
    PcCardShape v = {.mode = (short)cfg[0],
                     .count = (short)(cfg[0] >> 16),
                     .vertices = duel_command_ref(cfg + 1),
                     .uv = duel_command_ref(cfg + 2),
                     .texture = duel_command_ref(cfg + 3),
                     .format = cfg[4],
                     .us = cfg[4] >> 8,
                     .vs = cfg[4] >> 16,
                     .texflags = cfg[4] >> 24,
                     .texture_address = (int)cfg[5],
                     .palette = (int)cfg[6],
                     .options = cfg[10]};
    if (!v.vertices || !!v.uv != !!cfg[2] || !!v.texture != !!cfg[3] || v.us > 7 || v.vs > 7)
        return 0;
    memcpy(&v.position, cfg + 7, sizeof v.position);
    *out = v;
    return 1;
}
static void Script_FinishModelLoad(void *ptr) {
    PcCardObject *o = ptr;
    o->flags &= ~1024u;
}
int Script_QueueModelLoad(PcCardObject *o) {
    PcCardShape *s = &o->shape;
    if (s->texture) {
        Request request = {.callback = Script_FinishModelLoad, .arg = o};
        size_t len = strlen(s->texture);
        if (len >= sizeof request.name)
            abort();
        memcpy(request.name, s->texture, len + 1);
        request.a = s->texture_address < 0 || (s->options & 1) ? -1 : s->texture_address;
        request.b = s->palette < 0 || (s->options & 2) ? -1 : s->palette;
        if (request.a >= 0 || request.b >= 0) {
            /* EUR sets busy even when the name is empty or the ring is full.
             * Only a queued request can later clear it via its callback. */
            LoadQueue_AddOrReplace(&request);
            o->flags |= 1024;
        }
    }
    return 1;
}
int Script_ResetModel(PcCardObject *o, const PcCardShape *s) {
    *o = (PcCardObject){.state = o->state,
                        .shape = *s,
                        .position = s->position,
                        .scale = {{4096, 4096, 4096}},
                        .flags = 0xf007};
    o->delta[0].x = 0x1f0;
    o->attributes[1] = 2;
    for (int i = 0; i < 6; i++)
        o->axes[i].id = -1;
    return Script_QueueModelLoad(o);
}
int pc_load_shape_command(PcCardObject *o) {
    unsigned *p = o->state.pc, op = *p >> 24;
    if (op != 0x40 && op != 0x41)
        return 0;
    int n = ScriptObject_ReadOperand(&o->state, (*p >> 16) & 255, (unsigned short)*p);
    PcCardShape s;
    if (!pc_decode_card_shape(p + 1, n, &s))
        abort();
    if (op == 0x41) {
        if (p[2] != 0x80000000u)
            s.texture_address = (int)((unsigned)s.texture_address + p[2]);
        if (p[3] != 0x80000000u)
            s.palette = (int)((unsigned)s.palette + p[3]);
    }
    Script_ResetModel(o, &s);
    o->state.pc += op == 0x40 ? 2 : 4;
    return 1;
}

static void Script_DrawModelVertices(PcCardObject *o) {
    const PcCardShape *s = &o->shape;
    /* Largest EUR shape contains three quads. Reserve room for three
     * rotations, scale and a camera transform as well as every UV. */
    unsigned words[144], n = 0;
    if ((unsigned)s->count > 3 || (unsigned)s->mode > 3)
        abort();
    words[n++] = 0x11;
    words[n++] = 0x1c;
    for (int i = 0; i < 3; i++)
        words[n++] = (unsigned)o->position.components[i] + o->delta[1].components[i];
    void (*const rotate[3])(int *, int) = {Object3d_MakeRotationX, Object3d_MakeRotationY, Object3d_MakeRotationZ};
    for (int i = 2; i >= 0; i--) {
        unsigned a = ((unsigned)o->rotation.components[i] & 4095) << 4;
        if (a) {
            int m[12];
            rotate[i](m, a);
            words[n++] = 0x1a;
            memcpy(words + n, m, 36);
            n += 9;
        }
    }
    if (o->scale.x != 4096 || o->scale.y != 4096 || o->scale.z != 4096) {
        words[n++] = 0x1b;
        memcpy(words + n, &o->scale, 12);
        n += 3;
    }
    if (o->flags & 8) {
        words[n++] = 0x19;
        memcpy(words + n, pc_script_camera_matrix(), 48);
        n += 12;
    }
    words[n++] = 0x30;
    words[n++] = 0x7fff7fff;
    words[n++] = 0x31;
    words[n++] = 0x4210;
    words[n++] = 0x2a;
    int textured = s->texture && s->uv;
    if (textured) {
        words[n++] = ((unsigned)s->texture_address >> 3) | ((unsigned)s->format << 26) | 0x40000000u |
                     (s->us << 20) | (s->vs << 23) | ((s->texflags & 1) << 29);
        words[n++] = 0x2b;
        words[n++] = s->palette < 0 ? 0u : (unsigned)s->palette >> (4 - (s->format == 2));
    } else
        words[n++] = 0;
    words[n++] = 0x29;
    words[n++] = (o->flags & 0x90 ? 0x800 : 0) | 0x81 | ((unsigned)pc_card_polygon(o) << 24) |
                 ((unsigned)(o->delta[0].x >> 4) << 16);
    words[n++] = 0x40;
    words[n++] = s->mode;
    words[n++] = 0x21;
    words[n++] = 0x10000;
    int count = s->mode == 0 ? 3 * s->count : s->mode == 1 ? 4 * s->count : 0;
    for (int j = 0; j < count; j++) {
        if (s->mode == 1 && textured) {
            int u = ((int)gTextureSizeTexels[s->us] * s->uv[j].u) >> 8;
            int v = ((int)gTextureSizeTexels[s->vs] * s->uv[j].v) >> 8;
            words[n++] = 0x22;
            words[n++] = (unsigned short)u | ((unsigned)v << 16);
        }
        PcCardVertex v = s->vertices[j];
        words[n++] = 0x23;
        words[n++] = v.x | ((unsigned)v.y << 16);
        words[n++] = v.z;
    }
    words[n++] = 0x41;
    words[n++] = 0x12;
    words[n++] = 1;
    MI_SendGXCommand(gGxDmaChannel, words, n * sizeof *words);
}
int Script_DrawModel(void *ptr) {
    PcCardObject *o = ptr;
    if (!(o->flags & 1))
        return 1;
    unsigned mode = 2;
    memcpy(host_io + 0x440, &mode, 4);
    PcCardVector *vectors[] = {&o->position, &o->delta[1], &o->scale};
    if (!(o->flags & 16))
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                vectors[i]->components[j] = (int)((unsigned)vectors[i]->components[j] << 4);
    if (o->flags & 4) {
        if ((o->flags & 2) && o->delta[0].x && !pc_card_occluded(o))
            Script_DrawModelVertices(o);
    } else
        Script_ApplyModelTransform(o);
    if (!(o->flags & 16))
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                vectors[i]->components[j] >>= 4;
    return 1;
}
