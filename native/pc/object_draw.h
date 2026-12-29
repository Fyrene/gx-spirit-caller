#pragma once
#include "card_pool.h"
#include <stdint.h>
typedef struct {
    int m[12];
} Mtx;
struct M43 {
    int m[12];
};
struct s_020115a8 {
    int a, z0, z1, z2, b, z3, z4, z5, c, z6, z7, z8;
};
typedef struct {
    int m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23;
} mtx33_t;
typedef struct {
    int sx, sy, sz;
    uint16_t rx, ry, rz;
    int tx, ty, tz;
} NodePose;
typedef struct {
    char prefix[0x41];
    signed char parent, child;
    signed char visible;
    short count, start;
    NodePose pose;
} ModelNode;
typedef struct {
    uint16_t stride, period, base;
} PoseChannel;
typedef struct {
    uint16_t pad;
    PoseChannel channel[9];
} PoseTrack;
typedef struct {
    int frames;
    int *scale, *rotation, *translation;
    int track_count;
    PoseTrack *tracks;
} PoseData;
void Object3d_CopyMatrix(Mtx *, Mtx *);
void Object3d_MultiplyMatrices(Mtx *, Mtx *, Mtx *);
void Object3d_MakeScaleMatrix(struct s_020115a8 *, int, int, int);
void Object3d_MakeTranslationMatrix(mtx33_t *, int, int, int);
void Object3d_MakeRotationX(int *, int);
void Object3d_MakeRotationY(int *, int);
void Object3d_MakeRotationZ(int *, int);
void MTX_Concat43(struct M43 *, struct M43 *, struct M43 *);
void Object3d_TransformNodes(Context *, int, Mtx *, Mtx *);
void Object3d_TransformAnimatedNodes(Context *, int, Mtx *, Mtx *);
void Object3d_UpdateFade(void);
void Object3d_Draw(void);
struct El02010f84 {
    Mtx view;   /* 0x00-0x2f: identity-Q12-matrix-shaped init via Object3d_SetIdentityMatrix(&e[i]) */
    Mtx normal; /* 0x30-0x5f: same, via Object3d_SetIdentityMatrix((char*)&e[i]+0x30) */
    int f60;
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    short h94;
    short h96;
    short h98;
    short h9a;
    int f9c;
    int fa0;
    char pad_a4[4]; /* 0xa4-0xa7: unconfirmed, true gap */
    int fa8;
    void (*fac)(struct El02010f84 *);
    int (*fb0)(struct El02010f84 *); /* holds &Object3d_SetOrthographicView in mode 1, 0 otherwise */
    int fb4;
};

typedef struct El02010f84 Camera;
Camera *Object3d_InitView(int, int);
Camera *Object3d_GetView(int);
typedef struct {
    int active, value;
    short start, end, duration, elapsed;
} FadeState;
extern FadeState gObject3dFade;

typedef struct {
    char pad[0x40];
    signed char light0, light1, light2, light3, cull, alpha, b46, palette, texture, b49, b4a;
    signed char rgb[12];
    char end;
} ModelMaterial;
int Object3d_ApplyMaterial(Context *,int);
void Object3d_DrawNode(Context *,int);
