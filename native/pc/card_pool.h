#pragma once
#include "script_player.h"
#include "script-model.h"
#include <stdint.h>

typedef struct {
    uint16_t first, field, padding, limit;
    unsigned flags;
    int count;
    unsigned reserved;
    Context *objects;
} PcObject3dState;
extern PcObject3dState gObject3dState;

typedef struct {
    int x, y, z;
} PcCardVector;
typedef struct {
    PcCardVector vector;
    short id;
    signed char mode;
    unsigned char active : 1, rest : 7;
} PcCardAxis;
typedef struct {
    const char *file, *model, *animations[5];
    PcCardVector position;
    int extra;
} PcCardInput;

typedef struct {
    PcScriptState state;
    PcCardInput input;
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
