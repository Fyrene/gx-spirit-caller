#include "object_update.h"
/* The five original controls share the same four direction bits.
 * Select and rewind also stop playback. Mode 7 rearms a channel. */
#define SET_DIRECTION(s, m)                                                                            \
    do {                                                                                               \
        switch (m) {                                                                                   \
        case 0:                                                                                        \
        case 5:                                                                                        \
        case 6:                                                                                        \
            (s)->b1 = (s)->b2 = (s)->b3 = (s)->b4 = 0;                                                 \
            break;                                                                                     \
        case 1:                                                                                        \
            (s)->b1 = 1;                                                                               \
            (s)->b2 = (s)->b4 = 0;                                                                     \
            break;                                                                                     \
        case 2:                                                                                        \
            (s)->b2 = 1;                                                                               \
            (s)->b1 = (s)->b3 = 0;                                                                     \
            break;                                                                                     \
        case 3:                                                                                        \
            (s)->b3 = 1;                                                                               \
            (s)->b2 = 0;                                                                               \
            break;                                                                                     \
        case 4:                                                                                        \
            (s)->b4 = 1;                                                                               \
            (s)->b1 = 0;                                                                               \
            break;                                                                                     \
        }                                                                                              \
    } while (0)

int Object3d_SetNodeAnimationMode(Context *o, int mode, unsigned value, int loop) {
    if (!o || !o->simple)
        return 0;
    struct SimpleFlags *s = &o->simpleflags;
    s->on = 1;
    s->loop = loop;
    if (!mode || mode == 6)
        s->value = mode ? value : 0;
    SET_DIRECTION(s, mode);
    return 1;
}
int Object3d_SetMatrixAnimationMode(Context *o, unsigned mode, unsigned value, int loop) {
    if (!o || !o->animdata)
        return 0;
    for (unsigned i = 0; i < o->animdata->count; i++) {
        AnimEntry *e = o->animentries + i;
        e->flags.on = 1;
        if (loop >= 0)
            e->flags.loop = loop;
        if (!mode || mode == 6) {
            if (!mode)
                value = 0;
            for (int j = 0; j < 5; j++)
                e->values[j] = (AnimValue){(short)value, 0};
            e->flags.value = value;
        }
        if (mode == 7)
            e->flags.done = 0;
        SET_DIRECTION(&e->flags, mode);
    }
    return 1;
}
int Object3d_SetColourAnimationMode(Context *o, unsigned mode, int value, int loop) {
    if (!o || !o->tiledata)
        return 0;
    for (unsigned i = 0; i < o->tiledata->count; i++) {
        TileEntry *e = o->tileentries + i;
        e->flags.on = 1;
        if (loop >= 0)
            e->flags.loop = loop;
        if (!mode || mode == 6) {
            if (!mode)
                value = 0;
            for (int j = 0; j < 13; j++) {
                Cell *cell = o->tiledata->groups[i]->cells[j];
                int height = cell->height;
                if (height && value < height * cell->width) {
                    e->values[j].value = value;
                    e->values[j].q = value / height;
                } else
                    e->values[j].value = e->values[j].q = 0;
            }
        }
        if (mode == 7)
            e->flags.done = 0;
        SET_DIRECTION(&e->flags, mode);
    }
    return 1;
}
static void set_track(TrackEntry *e, unsigned mode, int value, int loop, int count,
                      const unsigned short *lengths) {
    e->on = 1;
    if (loop >= 0)
        e->loop = loop;
    if (!mode || mode == 6) {
        if (!mode)
            value = 0;
        /* Both EUR tracks update only the low 30 bits of the position. */
        e->pos.index = 0;
        e->pos.previous = 0;
        e->pos.tick = value;
        for (int j = 0; j < count - 1; j++) {
            if (lengths[j + 1] > value)
                break;
            e->pos.index++;
        }
    }
    if (mode == 7)
        e->done = 0;
    SET_DIRECTION(e, mode);
}
int Object3d_SetTextureFrameMode(Context *o, unsigned mode, int value, int loop) {
    if (!o || !o->trackdataA)
        return 0;
    for (unsigned i = 0; i < o->trackdataA->count; i++) {
        TrackA *t = o->trackdataA->tracks[i];
        set_track(o->trackentriesA + i, mode, value, loop, t ? t->count : 0, t ? t->lengths : 0);
    }
    return 1;
}
int Object3d_SetVisibilityFrameMode(Context *o, unsigned mode, int value, int loop) {
    if (!o || !o->trackdataB)
        return 0;
    for (unsigned i = 0; i < o->trackdataB->count; i++) {
        TrackB *t = o->trackdataB->tracks[i];
        set_track(o->trackentriesB + i, mode, value, loop, t ? t->count : 0, t ? t->lengths : 0);
    }
    return 1;
}
