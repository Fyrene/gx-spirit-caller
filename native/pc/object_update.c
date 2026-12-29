#include "object_update.h"
#include "texture_queue.h"
#include <string.h>
/* Main 0200dd58. Defer release until the third update and remove pending
 * texture references before notifying the owner. */
void Object3d_ProcessRemoval(Context *object) {
    object->releaseCount++;
    if (object->releaseCount <= 2)
        return;
    Object3d_ReleaseTextures(object);
    TextureVram_CancelObjectUploads(object);
    if (object->release)
        object->release(object->self);
    memset(object, 0, sizeof *object);
}

void Object3d_Update(void) {
    int n, j;
    unsigned int i;
    for (n = 0; n < gObject3dState.count; n++) {
        Context *o = &gObject3dState.objects[n];
        if (o->reset)
            Object3d_ProcessRemoval(o);
        if ((o->parent && o->parent->active) || o->active)
            continue;
        Object3d_SetColourAnimationMode(o, 7, 0, -1);
        Object3d_SetMatrixAnimationMode(o, 7, 0, -1);
        Object3d_SetTextureFrameMode(o, 7, 0, -1);
        Object3d_SetVisibilityFrameMode(o, 7, 0, -1);
        if (o->simple && o->simpleflags.on) {
            struct SimpleFlags *s = &o->simpleflags;
            int old = s->value;
            int count = *o->simple;
            if (s->b1 || s->b3) {
                s->value++;
                if (s->value >= count) {
                    if (s->loop)
                        s->value = 0;
                    else
                        s->value = old;
                }
            } else if (s->b2 || s->b4) {
                s->value--;
                if (s->value < 0) {
                    if (s->loop)
                        s->value = count - 1;
                    else
                        s->value = old;
                }
            }
            if (s->b3 || s->b4) {
                s->b1 = 0;
                s->b2 = 0;
                s->b3 = 0;
                s->b4 = 0;
            }
        }
        if (o->tiledata) {
            for (i = 0; i < o->tiledata->count; i++) {
                TileEntry *e = &o->tileentries[i];
                TileGroup *g = o->tiledata->groups[i];
                if (g && g->count && !e->flags.done) {
                    for (j = 0; j < 13; j++) {
                        Cell *c = g->cells[j];
                        int old = e->values[j].value;
                        if (e->flags.b1 || e->flags.b3)
                            e->values[j].value++;
                        if (e->flags.b2 || e->flags.b4)
                            e->values[j].value--;
                        if (e->values[j].value < 0) {
                            if (e->flags.loop)
                                e->values[j].value = c->width * c->height - 1;
                            else
                                e->values[j].value = old;
                        }
                        if (e->values[j].value >= c->width * c->height) {
                            if (e->flags.loop)
                                e->values[j].value = 0;
                            else
                                e->values[j].value = old;
                        }
                    }
                    e->flags.done = 1;
                    if (e->flags.b3) {
                        e->flags.b3 = 0;
                        e->flags.b1 = 0;
                        e->flags.b4 = 0;
                        e->flags.b2 = 0;
                    }
                    if (e->flags.b4) {
                        e->flags.b3 = 0;
                        e->flags.b1 = 0;
                        e->flags.b4 = 0;
                        e->flags.b2 = 0;
                    }
                }
            }
        }
        if (o->animdata) {
            AnimGroup **groups = o->animdata->groups;
            if (!groups)
                continue;
            for (i = 0; i < o->animdata->count; i++) {
                AnimEntry *e = &o->animentries[i];
                if (groups[i] && groups[i]->count && !e->flags.done && e->flags.on) {
                    for (j = 0; j < 5; j++) {
                        if (e->flags.b1 || e->flags.b3) {
                            short tick = e->values[j].tick;
                            short index = e->values[j].index;
                            e->values[j].tick++;
                            if (e->values[j].tick >= groups[i]->anims[j]->lengths[e->values[j].index]) {
                                e->values[j].tick = 0;
                                e->values[j].index++;
                                if ((unsigned)e->values[j].index >= groups[i]->anims[j]->count) {
                                    if (e->flags.loop)
                                        e->values[j].index = 0;
                                    else {
                                        e->values[j].tick = tick;
                                        e->values[j].index = index;
                                    }
                                }
                            }
                        } else if (e->flags.b2 || e->flags.b4) {
                            int wrapped = 0;
                            short tick = e->values[j].tick;
                            short index = e->values[j].index;
                            e->values[j].tick--;
                            if (e->values[j].tick < 0) {
                                e->values[j].index--;
                                if (e->values[j].index < 0) {
                                    wrapped = 1;
                                    e->values[j].index = groups[i]->anims[j]->count - 1;
                                }
                                e->values[j].tick =
                                    groups[i]->anims[j]->lengths[e->values[j].index] - 1;
                                if (!e->flags.loop && wrapped) {
                                    e->values[j].tick = tick;
                                    e->values[j].index = index;
                                }
                            }
                        }
                    }
                    e->flags.done = 1;
                    if (e->flags.b3 || e->flags.b4) {
                        e->flags.b3 = 0;
                        e->flags.b4 = 0;
                        e->flags.b1 = 0;
                        e->flags.b2 = 0;
                    }
                }
            }
        }
        if (o->trackdataA) {
            for (i = 0; i < o->trackdataA->count; i++) {
                TrackA *t = o->trackdataA->tracks[i];
                TrackEntry *e = &o->trackentriesA[i];
                if (e->on && !e->done) {
                    if (t) {
                        TrackValue *pos = &e->pos;
                        if (e->b1 || e->b3) {
                            int limit;
                            pos->tick++;
                            if (pos->index < t->count - 1)
                                limit = t->lengths[pos->index + 1];
                            else
                                limit = t->length;
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= t->count) {
                                    pos->index = t->count - 1;
                                    if (e->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else
                                        pos->tick--;
                                }
                            }
                        } else if (e->b2 || e->b4) {
                            int limit;
                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0)
                                limit = t->lengths[pos->index];
                            else
                                limit = 0;
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (e->loop) {
                                        pos->tick = t->length;
                                        pos->index = t->count - 1;
                                    } else
                                        pos->tick++;
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    e->done = 1;
                    if (e->b3 || e->b4) {
                        e->b3 = 0;
                        e->b4 = 0;
                        e->b1 = 0;
                        e->b2 = 0;
                    }
                }
            }
        }
        if (o->trackdataB) {
            TrackB *t;
            unsigned int i;
            for (i = 0; i < o->trackdataB->count; i++) {
                t = o->trackdataB->tracks[i];
                TrackEntry *e = &o->trackentriesB[i];
                if (e->on && !e->done) {
                    if (t) {
                        TrackValue *pos = &e->pos;
                        if (e->b1 || e->b3) {
                            int limit;
                            pos->tick++;
                            if (pos->index < t->count - 1)
                                limit = t->lengths[pos->index + 1];
                            else
                                limit = t->length;
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= t->count) {
                                    pos->index = t->count - 1;
                                    if (e->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else
                                        pos->tick--;
                                }
                            }
                        } else if (e->b2 || e->b4) {
                            int limit;
                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0)
                                limit = t->lengths[pos->index];
                            else
                                limit = 0;
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (e->loop) {
                                        pos->tick = t->length;
                                        pos->index = t->count - 1;
                                    } else
                                        pos->tick++;
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    e->done = 1;
                    if (e->b3 || e->b4) {
                        e->b3 = 0;
                        e->b4 = 0;
                        e->b1 = 0;
                        e->b2 = 0;
                    }
                }
            }
        }
    }
}
