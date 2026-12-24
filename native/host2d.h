#pragma once
#include "platform.h"
#include "nitro/mi.h"
#include <stddef.h>

typedef unsigned char u8;
extern u8 host_io[0x2000],host_palette[0x800],host_vram[0xa4000],host_oam[2048];
#define LOOKS_FACE_SHIFT HOST_FACE_SHIFT
#define LOOKS_CLOTHES_SHIFT HOST_CLOTHES_SHIFT
#define LOOKS_DISK_SHIFT HOST_DISK_SHIFT
#define LOOKS_TITLE_SHIFT HOST_TITLE_SHIFT
#include "build/scene2d.h"
#undef LOOKS_FACE_SHIFT
#undef LOOKS_CLOTHES_SHIFT
#undef LOOKS_DISK_SHIFT
#undef LOOKS_TITLE_SHIFT
#include "game/newgame.h"

#define NNS_FndInitAllocatorForExpHeap(a,b,c) ((void)0)
#include "nitro/gx.h"
#define G2_GetBG0CharPtr() ((char *)host_vram)
#define G2_GetBG0ScrPtr() ((u16 *)(host_vram+0xe000))
#define NNS_G2dInitImageProxy(p) memset(p,0,sizeof(p))
#define NNS_G2dInitImagePaletteProxy(p) memset(p,0,sizeof(p))
#define NNS_G2dGetCellDataByIdx(bank,index) (index)
#define NNS_G2dGetAnimSequenceByIdx(bank,index) (bank)
#define NNS_G2dSetCellAnimationSpeed(anim,n) ((anim)->control.speed=(n))
#include "nnsys/g2d.h"
extern int host_obj_shown[2];
void NNS_G2dInitCellAnimation(CellAnimation *,AnimationBank *,CellBank *);
void NNS_G2dTickCellAnimation(CellAnimation *,int);
void NNS_G2dLoadImage1DMapping(void *,int,int,void *);
void NNS_G2dLoadPalette(void *,int,int,void *);
int NNS_G2dGetOamManagerOamCapacity(SpriteManager *);
int host_open(void);
void host_present(void);
size_t host_size(const void *p);
const u16 *host_layer(int screen,int layer);
int host_map_files(int,SpriteFiles *);
void host_obj_palette(const void *,int,int,int,int);
extern u8 host_obj_tiles[2][0x40000];
int host_bg_region(int layer,const u8 *p,int row,int rows,int destination);
void host_text_plane(int layer,int x,int y,int width,int height,const u8 *tiles,const u16 *pal);
int host_event_files(int,SpriteFiles *);
CellAnimation **event_sprites(int slot,int group,int tile,int palette);
void host_obj_begin(void);
Sprite *host_draw_cell(int,CellBank *,int,int *,int,int,int,int,int,int);
void host_obj_cell(CellAnimation *anim,int x,int y,int tile,int palette,int slot,int priority);
void dialogue_name(char *,const u16 *);

void host_release_scrolling(void);
