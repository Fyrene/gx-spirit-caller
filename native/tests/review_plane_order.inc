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
#define host_main_bg_ext test_main
static void test_obj(const void *,unsigned,unsigned);
static unsigned char *test_ext(unsigned slot){return main_ext+8192*slot;}
#define abort() longjmp(stopped,1)
#define fprintf(...) ((void)0)
#include "graphics.c"
#undef fprintf
#undef abort
size_t test_size(const void *p){assert(p);return available;}
u8 host_io[8192],host_palette[2048],host_vram[0xa4000],host_obj_tiles[2][0x40000];
u8 extended_obj[2][8192],host_sub_bg_ext[32768],host_main_bg_ext[2][32768];
static int layer,corpus,reference;
static u8 ref_tiles[0x20000],ref_palette[512],ref_map[8192];
static void test_obj(const void *p,unsigned at,unsigned n){
    if(corpus){
        assert(at+n<=sizeof ref_tiles);
        memcpy((reference?ref_tiles:host_obj_tiles[layer/5])+at,p,n);
        return;
    }
    assert(at==0 && n==32);memcpy(host_obj_tiles[layer/5],p,n);
}
static void tile(const void *p,unsigned at,unsigned n){
    if(corpus){
        assert(at+n<=sizeof ref_tiles);
        memcpy(ref_tiles+at,p,n);
        return;
    }
    assert(at==0 && n==64);memcpy(pc_bg_base(layer/5)+16384,p,n);
}
static unsigned palette_pos;
static void palette(const void *p,unsigned at,unsigned n){
    if(corpus){
        assert(at+n<=sizeof ref_palette);
        memcpy(ref_palette+at,p,n);
        return;
    }
    assert(n==32);palette_pos=at+1;assert(*(const u8*)p==0x55);
}
static int mapped;
#define DC_FlushRange(p,n) ((void)0)
#define DC_StoreAll() ((void)0)
static u16 scratch[4096],expected[2];
#define Memory_AllocForGroup(size,align,group) scratch
#define Memory_FreeBlock(p) assert((p)==scratch)
#define _u32_div_f(a,b) ((unsigned)(a)/(b))
static void GraphicsLoad_CopyMap(uintptr_t src,int kind,int dest,int bytes){
    if(corpus){
        assert(kind==layer && dest>=0 && bytes>=0 && dest+bytes<=(int)sizeof ref_map);
        memcpy(ref_map+dest,(void *)src,bytes);
        return;
    }
    assert(kind==layer && !dest && bytes==4);
    memcpy(expected,(void *)src,4);
    mapped++;
}
/* LOAD */
static Obj br;
static Desc sr;
static struct F0201d778 pr;
/* RUN */
static GraphicsLoadRequest b;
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
        b=(GraphicsLoadRequest){.file=file,.paletteOffset=po,.tileOffset=to,.keepTiles=1};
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
/* Give the original only complete, safely backed blocks. Compare the
 * visible state after each truncated native request with that prefix. */
static void prefixes(void){
    int checks=0;
    for(int sub=0;sub<2;sub++)for(int obj=0;obj<2;obj++)
    for(int order=0;order<3;order++){
        _Alignas(int) u8 file[224]={0};
        Header *h=(void*)file;
        h->headerSize=20;
        size_t end[5]={20};
        layer=sub*5+(obj?4:0);
        for(int i=0;i<4;i++){
            u8 *p=file+end[i];
            Block *block=(void*)p;
            if(i==order){
                block->tag=obj?0x444a424f:0x54444742;
                block->size=obj?64:96;
                if(obj){p[28]=32;memset(p+32,0x33,32);}
                else{
                    p[8]=1;p[10]=2;p[12]=4;p[16]=2;p[18]=1;p[24]=64;
                    p[28]=13;p[30]=17;memset(p+32,0x33,64);
                }
            }else if(i==3){
                block->tag=0xdeadbeef;block->size=8;
            }else{
                block->tag=0x544c4150;block->size=44;p[8]=16;
                memset(p+12,0x50+i,32);
            }
            end[i+1]=end[i]+block->size;
        }
        corpus=1;
        host_io[sub*4096+8]=0x84;
        u8 *mem=pc_bg_base(sub),*dst=obj?host_obj_tiles[sub]:mem+16384;
        u8 *pal=host_palette+1024*sub+512*obj;
        for(available=0;available<=end[4];available++){
            memset(mem,0xa5,32);memset(ref_map,0xa5,32);
            memset(dst,0xa5,80);memset(ref_tiles,0xa5,80);
            memset(pal,0xa5,48);memset(ref_palette,0xa5,48);
            b=(GraphicsLoadRequest){.file=file,.layer=layer,.width=32,.height=32};
            pr=(struct F0201d778){.field14={.kind=layer}};
            br=(Obj){.kind=layer,.stride=32,.rows=32};
            sr=(Desc){.f14=layer};
            Ctx ctx={.header=h};
            h->count=0;
            while(h->count<4 && end[h->count+1]<=available)h->count++;
            reference=1;
            assert(!original(&ctx));
            reference=0;
            h->count=4;
            assert(attempt()==(available<end[4]?-1:0));
            assert(!memcmp(pal,ref_palette,48));
            assert(!memcmp(mem,ref_map,32));
            assert(!memcmp(dst,ref_tiles,80));
            checks++;
        }
    }
    corpus=0;
    printf("%d ordered block prefixes\n",checks);
}

/* GX_BeginLoadOBJExtPltt selects F or G. GXS uses I. Resolve the
 * resulting absolute address independently of the slot helper. */
static void destinations(void){
    _Alignas(int) u8 file[60]={0};
    Header *h=(void*)file;h->headerSize=16;h->count=1;
    Block *p=(void*)(file+16);p->tag=0x544c4150;p->size=44;
    file[24]=16;memset(file+28,0x55,32);available=sizeof file;
    int checks=0;
    unsigned bases[]={0x06890000,0x06894000,0x068a0000};
    for(int bank=0;bank<3;bank++)for(int adjacent=0;adjacent<2;adjacent++)
    for(int slot=0;slot<8;slot++)for(int off=0;off<=8192-32;off+=32){
        int sub=bank==2;
        layer=sub?9:4;
        host_io[0x245]=bank==0?0x85:0;
        host_io[0x246]=bank==1?0x85:adjacent?0x80:0x84;
        host_io[0x248]=adjacent?0x80:0x82;
        host_io[0x249]=0x83;
        b=(GraphicsLoadRequest){.file=file,.layer=layer,.paletteOffset=off,
            .useExtendedPalette=1,.extendedSlot=slot};
        pr=(struct F0201d778){.field10=off,.field18=slot<<14,.field14={.kind=layer,.flag4=1}};
        Ctx ctx={.header=h,.field10=off};
        palette_pos=0;
        assert(!original(&ctx));
        unsigned addr=palette_pos?bases[bank]+palette_pos-1:0;
        u8 *views[]={extended_obj[0],extended_obj[1],host_main_bg_ext[1]+0x2000,
            host_main_bg_ext[1]+0x4000,host_main_bg_ext[1]+0x6000,
            host_sub_bg_ext,host_sub_bg_ext+8192,host_vram+0xa2000};
        unsigned addresses[]={sub?0:bases[bank],sub?bases[bank]:0,0x06892000,0x06894000,
            0x06896000,0x06898000,0x0689a000,0x068a2000};
        for(int i=0;i<8;i++)memset(views[i]+off,0xa5,32);
        assert(!attempt());
        for(int i=0;i<8;i++){
            int hit=addr && addr==addresses[i]+off;
            if(i==3)hit=hit && !bank && adjacent;
            if(i==4 && !bank)hit=hit && adjacent;
            if(i==5 || i==6)hit=hit && adjacent;
            for(int j=0;j<32;j++)assert(views[i][off+j]==(hit?0x55:0xa5));
        }
        checks++;
    }
    printf("%d OBJ destinations\n",checks);
}
static void simultaneous(void){
    _Alignas(int) u8 file[60]={0};
    Header *h=(void*)file;h->headerSize=16;h->count=1;
    Block *p=(void*)(file+16);p->tag=0x544c4150;p->size=44;
    file[24]=16;available=sizeof file;
    u8 *banks[]={main_ext,host_sub_bg_ext,extended_obj[0],extended_obj[1]};
    int layers[]={0,5,4,9};
    host_io[0x245]=0x85;
    host_io[0x246]=0;
    host_io[0x248]=0x82;
    host_io[0x249]=0x83;
    corpus=1;
    for(int reverse=0;reverse<2;reverse++)for(int slot=0;slot<4;slot++){
        for(int i=0;i<4;i++)memset(banks[i],0xa5,i<2?32768:8192);
        for(int j=0;j<4;j++){
            int i=reverse?3-j:j;
            layer=layers[i];
            unsigned which=i<2?slot:0;
            memset(file+28,0x40+i,32);
            b=(GraphicsLoadRequest){.file=file,.layer=layer,.paletteOffset=8160,.unk20=16,
                .useExtendedPalette=1,.extendedSlot=which};
            assert(!attempt());
        }
        for(int i=0;i<4;i++){
            int off=8160+(i<2?slot*8192:0);
            for(int j=0;j<(i<2?32768:8192);j++)
                assert(banks[i][j]==(j>=off && j<off+16?0x40+i:0xa5));
        }
    }
    corpus=0;
}
static void check_files(const char *path){
    FILE *in=fopen(path,"rb");
    assert(in);
    unsigned n,files=0,maps=0,objects=0,wide=0;
    corpus=1;
    while(fread(&n,4,1,in)==1){
        assert(n>=28 && n<=0x100000);
        u8 *file=malloc(n);
        assert(file && fread(file,1,n,in)==n);
        available=n;
        Header *h=(void*)file;
        assert(h->headerSize==16 && h->count && !memcmp(file+16,"PALT",4));
        size_t pos=16u+word(file+20);
        assert(pos<=n && (h->count==1 || pos+32<=n));
        u8 *block=file+pos;
        int obj=h->count>1 && !memcmp(block,"OBJD",4);
        int bg=h->count>1 && !memcmp(block,"BGDT",4);
        assert(obj || bg || h->count==1);
        int w=bg?half(block+16):0,y=bg?half(block+18):0;
        assert(w<=64 && y<=64);
        wide+=bg && block[10]==4;
        objects+=obj;
        maps+=bg;
        for(int sub=0;sub<2;sub++){
            layer=sub*5+(obj?4:0);
            unsigned ctrl=4|(bg && block[8]?128:0)|(w>32?0x4000:0)|(y>32?0x8000:0);
            memcpy(host_io+4096*sub+8,&ctrl,2);
            u8 *mem=pc_bg_base(sub);
            u8 *dst=obj?host_obj_tiles[sub]:mem+16384;
            u8 *colors=host_palette+1024*sub+512*obj;
            memset(mem,0xa5,sizeof ref_map);
            memset(colors,0xa5,sizeof ref_palette);
            memset(ref_palette,0xa5,sizeof ref_palette);
            memset(ref_map,0xa5,sizeof ref_map);
            size_t span=obj?sizeof ref_tiles:0x1c000;
            memset(ref_tiles,0xa5,span);
            memset(dst,0xa5,span);
            b=(GraphicsLoadRequest){.file=file,.layer=layer,.width=w>32?64:32,.height=y>32?64:32,
                .useArea=1,.right=w,.bottom=y};
            br=(Obj){.kind=layer,.fixed=1,.right=w,.bottom=y,.stride=b.width,.rows=b.height};
            sr=(Desc){.f14=layer};
            pr=(struct F0201d778){.field14={.kind=layer}};
            Ctx ctx={.header=h};
            reference=1;
            assert(!original(&ctx));
            reference=0;
            assert(!attempt());
            assert(!memcmp(ref_palette,colors,sizeof ref_palette));
            assert(!memcmp(ref_map,mem,sizeof ref_map));
            assert(!memcmp(ref_tiles,dst,span));
            assert(b.unk12==sr.f12);
        }
        free(file);
        files++;
    }
    assert(feof(in) && !ferror(in));
    fclose(in);
    assert(files==1666 && maps==747 && objects==916 && wide==2);
    printf("both engines %u files %u maps %u wide %u sprites\n",files,maps,wide,objects);
    corpus=0;
}
int main(int argc,char **argv){
    map_cells();
    int same=0,partial=0,obj_offsets=0,truncated=0;
    host_io[0x245]=0x85;
    host_io[0x246]=0x80;
    host_io[0x249]=0x83;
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
        b=(GraphicsLoadRequest){.file=file,.layer=layer,.map=mo,.paletteOffset=po,.tileOffset=to,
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
        u8 *visible=dest;
        if(obj && ext && slot>0 && slot<4)
            dest=s?(slot==1?host_vram+0xa2000:NULL):host_main_bg_ext[1]+slot*8192;
        tiles[0]=visible[0]=0;
        if(dest)memset(dest,0,33);
        memset(mem,0,4);
        if(!mapped)memset(expected,0,sizeof expected);
        int r=attempt();
        assert(!palette_pos || palette_pos==1u+(ext?8192u*slot:0));
        if(dest){
            for(int i=0;i<32;i++)assert(dest[i]==(palette_pos?0x55:0));
            assert(!dest[32]);
        }
        if(dest!=visible)assert(!visible[0]);
        if(cut){assert(r==-1 && !mem[0] && !tiles[0]);truncated++;continue;}
        if(!obj && to==-1 && mo>=0){assert(mapped);partial++;}
        assert(!r && !memcmp(mem,expected,sizeof expected) && (tiles[0]!=0)==writes);
        if(obj && palette_pos>1)obj_offsets++;
        same++;
    }
    printf("planes %d matching %d map-only matches %d object slot offsets %d truncated stops\n",same,partial,obj_offsets,truncated);
    assert(same==2560 && partial==512 && obj_offsets==48 && truncated==2560);
    prefixes();
    destinations();
    simultaneous();
    if(argc==2)check_files(argv[1]);
}
