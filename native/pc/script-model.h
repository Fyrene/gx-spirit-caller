#pragma once
#include <nitro/mi.h>

typedef struct { char *v; int hi; } E8;
typedef struct { int a; short h4,h6; int w8,wc,w10,w14,w18,w1c; } Src_0200b250;
typedef struct { char a; char pad3[3]; short h4,h6; const char *w8; unsigned wc; const char *w10; unsigned w14,w18; int w1c; } Dst_0200b250;
typedef struct { int field0,field4; } SrcEntry_0200b2f4;
typedef struct { char *f0; unsigned f4,f8; } DestEntry_0200b2f4;
typedef struct { void *f00,*f04,*f08,*f0c,*f10,*f14,*f18,*f1c; } Obj2;
typedef struct { void *f00,*f04,*f08,*f0c,*f10,*f14,*f18,*f1c; int f20,f24,f28,f2c,f30; } Result;
typedef struct { char pad[0x20]; int f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44,f48,f4c,f50,f54,f58,f5c; } Source;
typedef struct {
 unsigned int b0:4; unsigned int b4:1; unsigned int b5:1; unsigned int b6:1; unsigned int b7:1; unsigned int b8:1; unsigned int b9:4; unsigned int b13:1; unsigned int b14:3; unsigned int b17:4; unsigned int rest:11;
} F60;
typedef struct {
 unsigned int alpha:5; unsigned int id:6; unsigned int pad11:10; unsigned int mode:4; unsigned int b25:1; unsigned int pad26:3; unsigned int b29:1; unsigned int b30:1; unsigned int b31:1;
} F7c;

#include "object_tracks.h"
typedef struct Context {
    Result model;
    int x,y,z,rx,ry,rz,sx,sy,sz;
    void (*draw)(struct Context *,int);
    int (*release)(struct Context *);
    struct Context *self;
    union {unsigned flags; F60 f60; struct {unsigned on:1,active:1,live:1,reset:1,mid:17,releaseCount:4,refs:5,upper:2;};
        struct {unsigned a:5,noalpha:1,scalealpha:1,lights:1,depth:1,fog:1,b10:1,owncull:1,b12:1,
            c0:1,c1:1,c2:1,c3:1,lightmask:4,rest:9,cull:2;} material;};
    unsigned short colors[4];
    int a;
    union {struct {int b,c,d;}; struct {unsigned enabled,scale,hidden;};};
    union {unsigned flags2; F7c f7c; struct {unsigned unused28:28,armed:1,tail:3;}; struct {unsigned low:26,cached:1,cached2:1,high:4;};
        struct {unsigned alpha:5,id:6,rest:5,mode:5,b21:8,animate:1,b30:1,ownlights:1;} poly;};
    union { void *f80; int *simple; }; struct SimpleFlags {unsigned on:1,b1:1,b2:1,b3:1,b4:1,loop:1; signed int value:16,rest84:10;} simpleflags;
    union {
        struct {void *f88,*f8c,*f90,*f94,*f98; int textureMode; void *fa0,*fa4,*fa8;};
        struct {
            AnimData *animdata; AnimEntry *animentries;
            TileData *tiledata; TileEntry *tileentries;
            TrackDataA *trackdataA; int trackMode; TrackEntry *trackentriesA;
            TrackDataB *trackdataB; TrackEntry *trackentriesB;
        };
    };
    int padac[4];
    struct {Dst_0200b250 texture; union {int value,index;};} entries[8];
    union {
        struct {DestEntry_0200b2f4 palette; union {int value,index;};} entries2[8];
        struct {int prior[47]; unsigned addr; int index; unsigned addr2;};
    };
    int index2;
    union {struct {unsigned mask,mask2;};struct {int global8,global10;};};
    void *f274; int reserved278; union { void *f27c; struct Context *parent; }; const unsigned **f280;
#ifdef GX_DIRECT
    void *archive;
#endif
} Context;

/* EUR 0200bff4 and 0200c23c operate on independent, decoded overrides. */
int pc_override_texture(Context *model, int key, int address, const Dst_0200b250 *source);
int pc_override_palette(Context *model, int key, int address);
