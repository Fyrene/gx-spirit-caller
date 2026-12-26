#pragma once
#include "script_player.h"
#include "script-model.h"
#include <stdint.h>

typedef struct {
    uint16_t first, field, ambient, limit;
    unsigned flags;
    int count;
    unsigned reserved;
    Context *objects;
} PcObject3dState;
extern PcObject3dState gObject3dState;

#include "script_motion.h"
typedef PcMotionVector PcCardVector;
typedef PcMotionState PcCardAxis;
typedef struct {
    const char *file, *model, *animations[5];
    PcCardVector position;
    int extra;
} PcCardInput;
typedef struct {
    uint16_t x, y, z;
} PcCardVertex;
typedef struct {
    int16_t u, v;
} PcCardUV;
typedef struct {
    short mode, count;
    const PcCardVertex *vertices;
    const PcCardUV *uv;
    const char *texture;
    unsigned char format, us, vs, texflags;
    int texture_address, palette;
    PcCardVector position;
    unsigned options;
} PcCardShape;

typedef struct {
    PcScriptState state;
    union {
        PcCardInput input;
        PcCardShape shape;
    };
    void *resources[4];
    Context *target;
    short index;
    unsigned char borrowed, animation;
    PcCardVector position, rotation, scale, delta[3];
    PcCardAxis axes[6];
    int parameters[3];
    uint16_t attributes[5], flags;
} PcCardObject;

typedef struct {
    PcCardObject *entries;
    int count;
    struct {
        unsigned char mode, pad[3];
        uint16_t width, height;
        int values[6];
    } work;
    struct {
        short first, count;
    } ranges[3];
    uint16_t counter, reserved;
} PcCardPool;
extern PcCardPool data_0219a8ec;
int func_02024430(int count);
int func_020244e8(void);
int func_0202455c(void);
void *func_02024574(const void *commands);
int func_020245e8(void *object);
int func_02026f78(const int counts[3]);
int func_0200f01c(Context *target);
int func_02025a10(PcCardObject *object);
int func_020264f0(PcCardObject *object);
