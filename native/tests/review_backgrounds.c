#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void *GraphicsFile_GetMap(void *), *GraphicsFile_GetBackgroundTiles(void *);
extern unsigned short *GraphicsFile_GetPalette(void *);
extern int GraphicsFile_GetMapEntrySize(void *), GraphicsFile_GetPaletteSize(void *);
extern int String_Find(const char *,const char *);
extern void MI_DmaFill32(int,void *,unsigned,unsigned);
extern void MI_DmaFill32Async(int,void *,unsigned,unsigned,unsigned,unsigned);

#include "script_bg.h"
#include "resources.h"
extern unsigned char host_palette[2048];
extern int Script_InitShared(int);
static int background_fade(const char *path, const unsigned char *src, int mode) {
    int baseline=duel_live_bytes(0),size=mode==1?512:32;
    CHECK(Script_InitShared(1));
    PcScriptBg b={.loaded=1,.input={.name=path,.colors=mode},.target={.a=48,.b=32}};
    Request request={.type=1,.sub=&b.target,.arg=&b,.name="queued"};
    CHECK(LoadQueue_AddOrReplace(&request));
    CHECK(Script_SetBackgroundPaletteTransition(&b,-3,9)==1 && b.palette && b.animate && !b.counter);
    CHECK(b.duration==9 && b.value==-3 && !memcmp(b.palette,src,size));
    CHECK(duel_live_bytes(0)==baseline+size && b.target.b==32);
    unsigned short *original=b.palette;
    memset(host_palette,0xa5,sizeof host_palette);
    CHECK(Script_SetBackgroundPaletteTransition(&b,16,0)==1 && original==b.palette && !b.counter);
    CHECK(!b.animate && !b.duration && b.value==16 && !memcmp(b.palette,src,size));
    CHECK(b.target.b==-1 && b.target.a==48 && duel_pending(0)->arg==&b);
    for (int j=0;j<2048;j++) CHECK(host_palette[j]==(j<size?(j&1?127:255):165));
    CHECK(Script_SetBackgroundPaletteTransition(&b,3,-1)==1 && !b.palette && !b.animate && b.value==16);
    CHECK(Script_SetBackgroundPaletteTransition(&b,0,-1)==1 && duel_live_bytes(0)==baseline);
    CHECK(Script_InitShared(1));
    return 0;
}

#include "bg_banks.h"
static int tested[2],different[2];
static int placement(const char *path,const unsigned char *f,int m,int mode) {
    unsigned short w,h;
    unsigned bytes;
    memcpy(&w,f+m-12,2);
    memcpy(&h,f+m-10,2);
    memcpy(&bytes,f+m-4,4);
    if (w>32 || h>32 || bytes>0x18000 || bytes%(32<<mode) || strlen(path)>=32) return 0;
    int baseline=duel_live_bytes(0);
    for (int sub=0;sub<2;sub++) {
        unsigned char expected[8192];
        memset(expected,0xa5,sizeof expected);
        unsigned char *vram=pc_bg_base(sub);
        memset(vram,0xa5,sizeof expected);
        unsigned x=3+sub*32,y=5+sub*32;
        for (int row=0;row<h;row++) {
            int target=w==32?32*row:(row+5)*32+3;
            memcpy(expected+2*target,f+m+2*w*row,w*2);
        }
        CHECK(Script_InitShared(1));
        PcScriptBg obj={.layer=4*sub};
        obj.state.values[31]=77;
        PcBgInput r={.name=path,.colors=mode,.position={.x=x*16+3,.y=y*16+5}};
        CHECK(Script_ResetBackground(&obj,&r)==1 && obj.busy && obj.state.values[31]==77);
        CHECK(obj.active && obj.visible && obj.loaded && obj.motion.id==-1);
        CHECK(LoadQueue_Run(1)==1 && obj.busy && duel_pending(0)->data);
        CHECK(LoadQueue_Run(2)==1 && !obj.busy && !duel_pending(0));
        CHECK(duel_live_bytes(0)==baseline);
        tested[w==32]++;
        different[w==32]+=memcmp(expected,vram,sizeof expected)!=0;
    }
    return 0;
}

static int check_dma(void){
    unsigned dst[258],expected[258];
    for(int channel=0;channel<4;channel++)for(int async=0;async<2;async++)
        for(int words=0;words<=256;words++) {
            unsigned fill=0x5ca7b182u^(channel*0x10000u+words);
            memset(dst,0xaa,sizeof dst);
            memset(expected,0xaa,sizeof expected);
            for(int i=1;i<=words;i++)expected[i]=fill;
            if(async)MI_DmaFill32Async(channel,dst+1,fill,words*4,0,0);
            else MI_DmaFill32(channel,dst+1,fill,words*4);
            CHECK(!memcmp(dst,expected,sizeof dst));
        }
    return 0;
}
static int strings(const char *text){
    int n=(int)strlen(text);
    CHECK(String_Find(text,"")==n);
    CHECK(String_Find(text,"\xff")==-1);
    for(int start=0;start<n;start++)
        for(int width=1;width<=n-start;width++){
            char key[80];
            memcpy(key,text+start,width);
            key[width]=0;
            CHECK(String_Find(text,key)==strstr(text,key)-text);
        }
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!check_dma());
    CHECK(!strings("") && !strings("\x81\x82\x81\x83"));
    int count=0,maps=0,wide=0;
    int n,p,colors,m,width,tiles;
    char path[80];
    while(scanf("%d %d %d %d %d %d %79[^\r\n]",&n,&p,&colors,&m,&width,&tiles,path)==7){
        unsigned char *f=func_02006c0c(path,4,0);
        CHECK(f && card_length(f)==(size_t)n);
        CHECK(!strings(path));
        CHECK((void *)GraphicsFile_GetPalette(f)==f+p && GraphicsFile_GetPaletteSize(f)==colors);
        CHECK(GraphicsFile_GetMapEntrySize(f)==width);
        CHECK(GraphicsFile_GetMap(f)==(m?f+m:NULL));
        if(m){
            CHECK(GraphicsFile_GetBackgroundTiles(f)==f+tiles);
            int mode=f[m-20];
            CHECK((mode==0 || mode==1) && n>=p+(mode?512:32));
            CHECK(!background_fade(path,f+p,mode));
            if (width==2) CHECK(!placement(path,f,m,mode));
            maps++;
            wide+=width==4;
        }
        count++;
    }
    printf("%d palettes, %d maps including %d wide, 2056 fills\n",count,maps,wide);
    fprintf(stderr,"map origin mismatch: narrow %d/%d full %d/%d\n",
            different[0],tested[0],different[1],tested[1]);
    CHECK(tested[0]==382 && tested[1]==1030 && !different[0] && !different[1]);
    CHECK(count==1666 && maps==747 && wide==2);
    return 0;
}
