#include "model_instance.h"
#include "camera_ports.h"
#include <nitro/g3.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

extern unsigned char host_io[8192];
extern int gGxDmaChannel;
extern const signed char data_020b4908[256];
static _Thread_local PcGeometrySink submit;
void pc_bind_geometry(PcGeometrySink sink) { submit = sink; }
void MI_SendGXCommand(unsigned dma, const void *data, unsigned bytes) {
    if (!bytes)
        return;
    if (!submit) {
        fputs("GX display list requires a bound geometry consumer\n", stderr);
        abort();
    }
    if (!data || (bytes & 3))
        abort();
    submit(dma, data, bytes);
}

static void mode(unsigned n) { memcpy(host_io + 0x440, &n, sizeof n); }
void func_0208ea74(const unsigned *m) {
    int v[16];
    for (int i = 0; i < 16; i++)
        v[i] = (int)(i < 12 ? m[i] << 4 : m[i]);
    mode(3);
    camera_load(3, v, 16);
}
static unsigned next_word(const unsigned *words, unsigned at, unsigned count) {
    unsigned cmd = words[at];
    if (cmd >= 256)
        abort();
    unsigned end = at + 1 + data_020b4908[cmd];
    if (end > count)
        abort();
    return end;
}
/* 0200da18. Small models restore hardware matrix slots from within the
 * list. Larger models split the same stream at restore commands and load
 * the two matrices from their host-owned transform table. */
void func_0200da18(Context *o, int idx) {
    if (!o)
        return;
    /* The EUR root can have no node. Avoid arithmetic on a null base. */
    if (!idx && !o->model.f08)
        return;
    ModelNode *node = (ModelNode *)o->model.f08 + idx;
    int visible = node->visible;
    if (o->flags & 16)
        visible = (unsigned)idx < 32 && ((unsigned)o->a & (1u << idx));
    if (o->trackdataB) {
        TrackB *t = o->trackdataB->tracks[idx];
        if (t->pad)
            visible = ((unsigned char *)t->pad8)[o->trackentriesB[idx].pos.index];
    }
    const signed char *indices = o->model.f14;
    for (int i = 0; visible && i < node->count; i++) {
        int pos = node->start + i * 2;
        int material = indices[pos];
        if (!func_0200cf88(o, material))
            continue;
        E8 *list = (E8 *)o->model.f04 + indices[pos + 1];
        unsigned *words = (unsigned *)list->v;
        unsigned count = (unsigned)list->hi / 4;
        if (o->flags2 & (1u << 30)) {
            for (unsigned j = 0; j < count;) {
                unsigned next = next_word(words, j, count);
                if (words[j] == 0x30)
                    words[j + 1] = (words[j + 1] & 65535) | ((unsigned)gObject3dState.ambient << 16);
                j = next;
            }
        }
        if (o->f280) {
            const unsigned *transform = o->f280[material];
            if (transform) {
                func_0208ea74(transform);
                mode(2);
            }
        }
        if (!o->model.f10)
            MI_SendGXCommand(gGxDmaChannel, words, list->hi);
        else {
            unsigned j = 0;
            while (j < count) {
                if (words[j] == 0x14) {
                    unsigned next = next_word(words, j, count);
                    unsigned k = words[j + 1];
                    if (k >= (unsigned)o->model.f20)
                        abort();
                    Mtx *matrices = o->model.f10;
                    mode(2);
                    G3_LoadMtx43(&matrices[k * 2 + 1]);
                    mode(1);
                    G3_LoadMtx43(&matrices[k * 2]);
                    j = next;
                } else {
                    unsigned k = j;
                    while (k < count && words[k] != 0x14)
                        k = next_word(words, k, count);
                    MI_SendGXCommand(gGxDmaChannel, words + j, (k - j) * 4);
                    j = k;
                }
            }
        }
        unsigned color = 0x7fff;
        memcpy(host_io + 0x480, &color, 4);
    }
    if (node->parent != -1)
        o->draw(o, node->parent);
    if (node->child != -1)
        o->draw(o, node->child);
}
