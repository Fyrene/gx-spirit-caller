#include "frame_vram.h"
#include <stdlib.h>

/* data_02102120..02102197. The normal and compressed texture paths
 * share the same five records. Slots 1 and 2 each hold half a bank. */
Slot data_02102120[5] = {{~0u, ~0u, 0, 0, 0, 65535, 0},
                         {~0u, ~0u, 0, 1, 1, 65535, 0x20000},
                         {~0u, ~0u, 0, 1, 2, 65535, 0x30000},
                         {~0u, ~0u, 0, 0, 3, 65535, 0x40000},
                         {~0u, ~0u, 0, 0, 4, 65535, 0x60000}};
Slot *data_02102104[2] = {data_02102120, data_02102120 + 3};
Slot *data_0210210c[5] = {data_02102120 + 4, data_02102120 + 3, data_02102120, data_02102120 + 2,
                          data_02102120 + 1};
static unsigned short data_021a08e0;
Heap data_021a08e4;
TextureAlloc data_021020f4;
PaletteAlloc data_021020fc;
FrameFree data_021020f8, data_02102100;
static void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e) {
    data_0210210c[0] = data_02102120 + a;
    data_0210210c[1] = data_02102120 + b;
    data_0210210c[2] = data_02102120 + c;
    data_0210210c[3] = data_02102120 + d;
    data_0210210c[4] = data_02102120 + e;
}
static inline int front(u32 size, u32 *address) {
    int i;
    Slot *s;
    Slot *other;
    u32 half = size >> 1;
    for (i = 0; i < 2; i++) {
        s = data_02102104[i];
        if (s->enabled == 0)
            continue;
        if (s->end - s->start < size)
            continue;
        switch (s->kind) {
        case 0:
            other = &data_02102120[1];
            break;
        case 3:
            other = &data_02102120[2];
            break;
        default:
            abort();
        }
        if (other->enabled == 0)
            continue;
        if (other->end - other->start < half)
            continue;
        {
            u32 start = s->start;
            s->start = start + size;
            other->start += half;
            *address = start + s->offset;
        }
        return 1;
    }
    return 0;
}
static inline int back(u32 size, u32 *address) {
    int i;
    for (i = 0; i < 5; i++) {
        Slot *s = data_0210210c[i];
        if (s->enabled == 0)
            continue;
        if (s->end - s->start < size)
            continue;
        s->end -= size;
        *address = s->end + s->offset;
        return 1;
    }
    return 0;
}
u32 NNS_GfdAllocFrmTexVram(u32 size, u32 mode) {
    u32 address;
    u32 aligned;
    int found;
    if (size == 0)
        aligned = 16;
    else
        aligned = (size + 15) & ~15;
    if (aligned >= 0x7fff0)
        return 0;
    if (mode != 0)
        found = front(aligned, &address);
    else
        found = back(aligned, &address);
    if (found != 0) {
        return ((address >> 3) & 0xffff) | ((aligned >> 4) << 16) | (mode << 31);
    }
    return 0;
}

u32 NNS_GfdAllocFrmPlttVram(u32 size, int flag, int direction) {
    u32 result = 0;
    u32 pos, pad, total, next;
    if (size == 0)
        size = 8;
    else
        size = (size + 7) & ~7;
    if (size >= 0x7fff8)
        return 0;
    switch (direction) {
    case 1:
        pos = data_021a08e4.cur;
        if (flag)
            pad = (8 - (pos & 7)) & 7;
        else
            pad = (16 - (pos & 15)) & 15;
        total = size + pad;
        if (data_021a08e4.end - pos >= total) {
            u32 limit = pos + total;
            if (flag && limit > 0x10000)
                pos = 0;
            else {
                result = pos + pad;
                data_021a08e4.cur += total;
                pos = 1;
            }
        } else
            pos = 0;
        break;
    default: {
        u32 backpad, backtotal;
        u32 back = data_021a08e4.end;
        if (back >= size && (next = back - size, backpad = flag ? next & 7 : next & 15,
                             backtotal = size + backpad, back - data_021a08e4.cur >= backtotal)) {
            if (flag && back > 0x10000)
                pos = 0;
            else {
                result = data_021a08e4.end - backtotal;
                data_021a08e4.end = result;
                pos = 1;
            }
        } else
            pos = 0;
        break;
    }
    }
    if (pos)
        return ((size >> 3) << 16) | ((result >> 3) & 0xffff);
    return 0;
}

void NNS_GfdResetFrmTexVramState(void) {
    int count;
    int i;
    Slot *s;

    count = data_021a08e0;
    s = data_02102120;
    if ((unsigned int)count > 1) {
        count++;
    }
    for (i = 0; i < 5; i++) {
        if (i < count) {
            s->enabled = 1;
        } else {
            s->enabled = 0;
        }
        if (s->halfSize != 0) {
            s->start = 0;
            s->end = 0x10000;
        } else {
            s->start = 0;
            s->end = 0x20000;
        }
        s++;
    }
}
void NNS_GfdResetFrmPlttVramState(void) {
    data_021a08e4.cur = 0;
    data_021a08e4.end = data_021a08e4.base;
}
void NNS_GfdInitFrmTexVramManager(unsigned int count, int callbacks) {
    if (count <= 2)
        NNSi_GfdSetTexNrmSearchArray(4, 3, 2, 0, 1);
    else
        NNSi_GfdSetTexNrmSearchArray(4, 3, 0, 2, 1);
    data_021a08e0 = count;
    NNS_GfdResetFrmTexVramState();
    if (callbacks) {
        data_021020f4 = NNS_GfdAllocFrmTexVram;
        data_021020f8 = NNS_GfdFreeFrmTexVram;
    }
}
void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    data_021a08e4.base = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        data_021020fc = NNS_GfdAllocFrmPlttVram;
        data_02102100 = NNS_GfdFreeFrmPlttVram;
    }
}
