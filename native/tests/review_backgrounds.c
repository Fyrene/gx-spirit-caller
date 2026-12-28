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
            maps++;
            wide+=width==4;
        }
        count++;
    }
    printf("%d palettes, %d maps including %d wide, 2056 fills\n",count,maps,wide);
    CHECK(count==1666 && maps==747 && wide==2);
    return 0;
}
