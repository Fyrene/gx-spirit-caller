#include "object_draw.h"
#include "camera_ports.h"
#include "resources.h"
#include <nitro/g3.h>
#include <stdlib.h>
#include <stddef.h>
_Static_assert(sizeof(ModelNode) == 104 && offsetof(ModelNode, pose) == 72 && sizeof(PoseTrack) == 56,
               "node storage");

/* 0200bd90. Each channel uses a different period, stride and base. */
static NodePose sample_pose(const PoseData *data, int index, int frame) {
    int v[9];
    const int *tables[] = {data->scale, data->rotation, data->translation};
    if (frame < 0 || (unsigned)index >= (unsigned)data->track_count)
        abort();
    for (int i = 0; i < 9; i++) {
        const PoseChannel *c = &data->tracks[index].channel[i];
        if (!c->period)
            abort();
        v[i] = tables[i / 3][c->base + (unsigned)frame * c->stride % c->period];
    }
    return (NodePose){v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8]};
}

/* 0200c874 and 0200cb50 have the same traversal and two different
 * sources of transforms. Keep a pre-transform copy for the sibling. */
static void visit(Context *o, int idx, Mtx *a, Mtx *b, const PoseData *anim, unsigned depth) {
    if (!o)
        return;
    ModelNode *nodes = o->model.f08;
    if (!nodes && !idx)
        return;
    if (depth >= 128 || (unsigned)idx >= 128 ||
        (unsigned)idx >= duel_block_length(nodes) / sizeof *nodes)
        abort();
    ModelNode *node = nodes + idx;
    NodePose n = anim ? sample_pose(anim, idx, o->simpleflags.value) : node->pose;
    Mtx pos = *a, dir = *b, tmp;
    if (n.tx || n.ty || n.tz) {
        Object3d_MakeTranslationMatrix((mtx33_t *)&tmp, n.tx, n.ty, n.tz);
        Object3d_MultiplyMatrices(&pos, &tmp, &pos);
    }
    int angles[] = {n.rz, n.ry, n.rx};
    void (*rotate[])(int *, int) = {Object3d_MakeRotationZ, Object3d_MakeRotationY, Object3d_MakeRotationX};
    for (int k = 0; k < 3; k++)
        if (angles[k]) {
            rotate[k](tmp.m, angles[k]);
            Object3d_MultiplyMatrices(&pos, &tmp, &pos);
            Object3d_MultiplyMatrices(&dir, &tmp, &dir);
        }
    if (n.sx != 4096 || n.sy != 4096 || n.sz != 4096) {
        Object3d_MakeScaleMatrix((struct s_020115a8 *)&tmp, n.sx, n.sy, n.sz);
        Object3d_MultiplyMatrices(&pos, &tmp, &pos);
    }
    if (node->parent != -1)
        visit(o, node->parent, &pos, &dir, anim, depth + 1);
    for (int i = 0; i < o->model.f20; i++) {
        if (((int *)o->model.f0c)[i] != idx)
            continue;
        int shift = o->model.f30;
        if (shift >= 32)
            abort();
        if (shift > 0)
            for (int j = 0; j < 9; j++)
                pos.m[j] = (int)((unsigned)pos.m[j] << shift);
        if (o->model.f10) {
            Mtx *out = o->model.f10;
            out[2 * i] = pos;
            out[2 * i + 1] = dir;
        } else {
            camera_select(2);
            G3_LoadMtx43(&dir);
            camera_store_view(i);
            camera_select(1);
            G3_LoadMtx43(&pos);
            camera_store_view(i);
        }
        break;
    }
    if (node->child != -1)
        visit(o, node->child, a, b, anim, depth + 1);
}
void Object3d_TransformNodes(Context *o, int i, Mtx *a, Mtx *b) { visit(o, i, a, b, NULL, 0); }
void Object3d_TransformAnimatedNodes(Context *o, int i, Mtx *a, Mtx *b) {
    if (!o)
        return;
    if (!i && !o->model.f08)
        return;
    if (!o->f80)
        abort();
    visit(o, i, a, b, o->f80, 0);
}
