#undef NDEBUG
#include <assert.h>
#include "graphics.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
static jmp_buf stopped;
static size_t available;
static u8 main_ext[32768];
#define card_length test_size
#define GX_LoadOBJ test_obj
#define GXS_LoadOBJ test_obj
#define pc_main_bg_slot test_ext
#define host_io test_io
#define host_palette test_palette
#define host_vram test_vram
#define host_obj_tiles test_tiles
#define extended_obj test_extended
#define host_sub_bg_ext test_sub
static void test_obj(const void *,unsigned,unsigned);
static unsigned char *test_ext(unsigned slot){return main_ext+8192*slot;}
#define abort() longjmp(stopped,1)
#define fprintf(...) ((void)0)
#include "graphics.c"
#undef fprintf
#undef abort
size_t test_size(const void *p){assert(p);return available;}
u8 host_io[8192],host_palette[2048],host_vram[0xa4000],host_obj_tiles[2][0x40000];
u8 extended_obj[2][8192],host_sub_bg_ext[32768];
static int layer;
static void test_obj(const void *p,unsigned at,unsigned n){
    assert(at==0 && n==32);memcpy(host_obj_tiles[layer/5],p,n);
}
static void tile(const void *p,unsigned at,unsigned n){
    assert(at==0 && n==64);memcpy(pc_bg_base(layer/5)+16384,p,n);
}
static unsigned palette_pos;
static void palette(const void *p,unsigned at,unsigned n){
    assert(n==32);palette_pos=at+1;assert(*(const u8*)p==0x55);
}
static int mapped;
#define DC_FlushRange(p,n) ((void)0)
#define DC_StoreAll() ((void)0)
static u16 scratch[4096],expected[2];
#define Task_PostLocked(size,align,group) scratch
#define Task_InvokeLocked(p) assert((p)==scratch)
#define _u32_div_f(a,b) ((unsigned)(a)/(b))
static void GraphicsLoad_CopyMap(uintptr_t src,int kind,int dest,int bytes){
    assert(kind==layer && !dest && bytes==4);
    memcpy(expected,(void *)src,4);
    mapped++;
}
#define func_0201ddac(o,x,y) (0)
/* LOAD */
static Obj br;
static Desc sr;
static struct F0201d778 pr;
/* RUN */
static BackgroundLoad b;
static int attempt(void){
    if(setjmp(stopped))return -1;
    return GraphicsLoad_Run(&b);
}
static void map_cells(void){
    _Alignas(int) u8 file[156]={0};
    Header *h=(void*)file;h->headerSize=16;h->count=2;
    Block *pal=(void*)(file+16),*block=(void*)(file+60);
    pal->tag=0x544c4150;pal->size=44;file[24]=16;
    block->tag=0x54444742;block->size=96;
    file[72]=4;file[76]=2;file[78]=1;file[84]=64;
    memset(file+92,0x33,64);
    available=sizeof file;
    layer=0;
    u8 *mem=pc_bg_base(0);
    memset(mem+16384,0x77,64);
    for(int bits=0;bits<8;bits++){
        file[68]=bits&1;
        host_io[8]=4+128*file[68];
        int po=bits&2?-1:0,to=bits&4?-1:0;
        b=(BackgroundLoad){.file=file,.paletteOffset=po,.tileOffset=to,.keepTiles=1};
        br=(Obj){.palette=po,.offset=to,.inhibit=1};
        for(unsigned n=0;n<65536;n+=2){
            u16 pair[]={n,n+1};
            memcpy(file+88,pair,4);
            mapped=0;
            assert(!GraphicsLoad_LoadBackground(&br,(Data*)block) && mapped==1);
            assert(!GraphicsLoad_Run(&b) && !memcmp(mem,expected,4));
        }
    }
    for(int i=0;i<64;i++)assert(mem[16384+i]==0x77);
    puts("524288 matching map cells");
}
int main(void){
    map_cells();
    int same=0,partial=0,obj_alias=0,truncated=0;
    for(layer=0;layer<10;layer++)for(int slot=0;slot<8;slot++)
    for(int bits=0;bits<32;bits++)for(int cut=0;cut<2;cut++){
        int obj=layer%5==4,s=layer/5,ext=bits&1;
        _Alignas(int) u8 file[160]={0};
        Header *h=(void*)file;h->headerSize=16;h->count=2;
        Block *pal=(void*)(file+16),*block=(void*)(file+60);
        pal->tag=0x544c4150;pal->size=44;file[24]=16;memset(file+28,0x55,32);
        block->tag=obj?0x444a424f:0x54444742;block->size=obj?64:96;
        if(obj){file[88]=32;memset(file+92,0x33,32);}
        else{
            file[68]=1;file[72]=4;file[76]=2;file[78]=1;file[84]=64;
            file[88]=1;file[90]=2;memset(file+92,0x33,64);
            host_io[s*4096+8+2*(layer%5)]=0x84;
        }
        available=60+block->size-cut;
        int po=bits&2?-1:0,to=bits&4?-1:0,mo=bits&8?-1:0,keep=bits>>4;
        b=(BackgroundLoad){.file=file,.layer=layer,.map=mo,.paletteOffset=po,.tileOffset=to,
          .useExtendedPalette=ext,.extendedSlot=slot,.keepTiles=keep,.width=32,.height=32};
        br=(Obj){.kind=layer,.palette=po,.dest=mo,.offset=to,.inhibit=keep};
        sr=(Desc){.f0c=to,.f14=layer};
        pr=(struct F0201d778){.field10=po,.field18=slot<<14,.field14={.kind=layer,.flag4=ext}};
        u8 *dest=ext?(obj?extended_obj[s]:ext_slot(s,slot&3)):host_palette+1024*s+512*obj;
        u8 *mem=pc_bg_base(s),*tiles=obj?host_obj_tiles[s]:mem+16384;
        mapped=palette_pos=0;tiles[0]=0;
        Ctx ctx={.header=h,.field10=po};
        assert(!original(&ctx));
        int writes=obj?tiles[0]!=0:to!=-1 && !keep;
        assert((tiles[0]!=0)==writes);
        tiles[0]=dest[0]=0;
        memset(mem,0,4);
        if(!mapped)memset(expected,0,sizeof expected);
        int r=attempt();
        assert((dest[0]==0x55)==!!palette_pos);
        if(cut){assert(r==-1 && !mem[0] && !tiles[0]);truncated++;continue;}
        if(!obj && to==-1 && mo>=0){assert(mapped);partial++;}
        assert(!r && !memcmp(mem,expected,sizeof expected) && (tiles[0]!=0)==writes);
        if(obj && palette_pos>1)obj_alias++;
        else same++;
    }
    printf("planes %d matching %d map-only matches %d object slot offsets %d truncated stops\n",same,partial,obj_alias,truncated);
    assert(same==2512 && partial==512 && obj_alias==48 && truncated==2560);
}
