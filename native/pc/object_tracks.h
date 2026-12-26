#pragma once
/* Decoded animation data. Track A carries two tables before its lengths,
 * track B only one. The two formats share their playback state. */
typedef struct {
    unsigned int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, done : 1, rest : 25;
} Flags;
typedef struct {
    unsigned int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1;
    signed int value : 16;
    unsigned done : 1, rest : 9;
} AnimFlags;
typedef struct {
    signed int q : 10, value : 10, rest : 12;
} TileValue;
typedef struct {
    Flags flags;
    TileValue values[13];
} TileEntry;
typedef struct {
    unsigned short width, height;
    void *data;
} Cell;
typedef struct {
    unsigned int count;
    int value;
    unsigned short a, b;
    Cell **cells;
} TileGroup;
typedef struct {
    unsigned int count;
    TileGroup **groups;
} TileData;
typedef struct {
    unsigned int count;
    int pad;
    void *values;
    unsigned short *lengths;
} Anim;
typedef struct {
    unsigned int count;
    unsigned short a, b;
    Anim **anims;
} AnimGroup;
typedef struct {
    unsigned int count;
    AnimGroup **groups;
} AnimData;
typedef struct {
    short tick, index;
} AnimValue;
typedef struct {
    AnimFlags flags;
    AnimValue values[5];
} AnimEntry;
typedef struct {
    int pad;
    unsigned short count, length;
    void *pad8;
    unsigned short *lengths;
} TrackB;
typedef struct {
    int pad;
    unsigned short count, length;
    void *pad8, *padc;
    unsigned short *lengths;
} TrackA;
typedef struct {
    unsigned int count;
    TrackA **tracks;
} TrackDataA;
typedef struct {
    unsigned int count;
    TrackB **tracks;
} TrackDataB;
typedef struct {
    signed int index : 10, previous : 10, tick : 10, rest : 2;
} TrackValue;
typedef struct {
    unsigned int on : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, loop : 1, done : 1, rest : 25;
    TrackValue pos;
} TrackEntry;
