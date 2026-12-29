/* Test the packed EUR scalar prefix separately from three host pointers. */
#include "font.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern void Text_SetSpaceWidth(TextState *,int);
extern int Text_GetWidthWithSpaces(char *,int,int);
extern int Text_GetWidthWithAdvance(char *,int,int);
extern void Text_FreeFonts(void);
extern void Text_LoadFonts(int);
extern void Text_LoadFontsTo(int,char *,int);
extern void Text_LoadHalfWidthFonts(int);
extern void Text_LoadSingleByteFonts(int);
_Static_assert(offsetof(TextState,rest)==40 && sizeof(TextState)==64,"native tail");
static int packed(void) {
    TextState t;
    char rest[]="A";
    for (unsigned i=0;i<65536;i++) {
        unsigned b=65535-i;
        memset(&t,0x55,sizeof t);
        Text_InitArea(&t,i+65536,b+65536);
        unsigned w[10]={i,b,0,0,0,0,0,255,0,15<<17};
        CHECK(!memcmp(&t,w,40) && !t.rest && !t.tiles && !t.draw);
        w[7]=0x12345678;
        w[8]=i*65537;
        w[9]=~w[8];
        memcpy(&t,w,40);
        t.rest=rest;
        t.tiles=rest+1;
        CHECK(Text_IsFull(&t)==((w[8]>>22)&1));
        Text_SetDelay(&t,b);
        w[7]=(w[7]&~255u)|(b&255);
        Text_SetOwnColours(&t,i,b);
        w[9]=(w[9]&~(255u<<17))|((i&15)<<17)|((b&15)<<21);
        CHECK(gTextSettings.colour==i && gTextSettings.shadow==b);
        Text_SetPadding(&t,b,i);
        w[9]=(w[9]&~0xff00u)|((b&15)<<8)|((i&15)<<12);
        Text_SetSpaceWidth(&t,i);
        w[6]=i&255;
        w[8]|=1u<<24;
        CHECK(!memcmp(&t,w,40));
        Text_SetSpaceWidth(&t,-1);
        w[8]&=~(1u<<24);
        CHECK(!memcmp(&t,w,40) && Text_GetRest(&t)==rest && t.tiles==rest+1);
        gTextState=t;
        Text_SetColours(b,i);
        w[9]=(w[9]&~(255u<<17))|((b&15)<<17)|((i&15)<<21);
        CHECK(!memcmp(&gTextState,w,40) && gTextSettings.colour==b && gTextSettings.shadow==i);
    }
    gTextState=(TextState){0};
    for (int w=0;w<=32;w++) for (int h=0;h<=32;h++) for (int p=0;p<16;p++) {
        unsigned short map[1026];
        memset(map,0xa5,sizeof map);
        Text_InitArea(&t,w,h);
        Text_WriteMap(&t,map+1,19,p);
        CHECK(map[0]==0xa5a5 && map[1025]==0xa5a5);
        for (int j=0;j<1024;j++) {
            int row=j/32,col=j%32;
            CHECK(map[j+1]==(row<h && col<w ? ((19+row*w+col)|(p<<12)) : 0xa5a5));
        }
    }
    puts("65536 packed states, 17424 map layouts");
    return 0;
}
static const unsigned char *sheet(int i,int col) {
    if (i>=5) return gTextSettings.mono[i-5][col];
    return (col ? gTextSettings.full : gTextSettings.widths)[i];
}
static int layout(int row,const unsigned char *width) {
    int size=8+2*row;
    for (int lang=-1;lang<=5;lang++) {
        Text_SetLanguage(lang);
        CHECK(gTextSettings.language==(lang>0));
        for (int ch='A';ch<='Z';ch++) {
            int w=(width[ch/2]>>((ch&1)*4))&15;
            char pair[]={(char)ch,(char)ch,0};
            CHECK(Text_GetWidth(pair,size)==w*2);
            if (lang<=0) continue;
            char gap[]={(char)ch,' ',(char)ch,0};
            for (int k=1;k<=32;k++) {
                CHECK(Text_GetWidthWithSpaces(gap,size,k)==w*2+k);
                CHECK(Text_GetWidthWithAdvance(pair,size,k)==k*2);
            }
        }
        if (lang<=0) {
            char wide[]={(char)0x82,(char)0xa0,0};
            CHECK(Text_GetWidth(wide,size)==size);
        }
    }
    return 0;
}
static int sheets(void) {
    unsigned names[18],paths[2];
    CHECK(card_main_data(0x020b46e0,names,sizeof names));
    CHECK(card_main_data(0x020c3cd0,paths,sizeof paths));
    const void *raw[18];
    size_t lengths[18],bytes=0;
    for (int j=0;j<18;j++) {
        char name[24],fmt[24],path[64];
        CHECK(card_main_data(names[j],name,sizeof name) && memchr(name,0,sizeof name));
        CHECK(card_main_data(paths[j>=10],fmt,sizeof fmt));
        const char *pattern=j>=10 ? "/LCFont/%s.LZbin" : "/font/%s.bin";
        CHECK(!memcmp(fmt,pattern,strlen(pattern)+1));
        snprintf(path,sizeof path,pattern,name);
        raw[j]=func_02006c0c(path,4,0);
        /* EUR table includes two nonexistent 16x16 sheets. */
        if (j==8 || j==9) {
            CHECK(!raw[j] && !strcmp(path,j==8 ? "/font/fw_r1616l.bin" : "/font/fw_r1616a.bin"));
            continue;
        }
        CHECK(raw[j]);
        lengths[j]=card_length(raw[j]);
        CHECK(lengths[j]);
        bytes+=(lengths[j]+3)&~(size_t)3;
    }
    int before=duel_live_bytes(2);
    char *buf=malloc(bytes+1);
    CHECK(buf);
    buf[bytes]=42;
    for (int mode=0;mode<3;mode++) {
        if (!mode) Text_LoadFonts(0x1ef);
        if (mode==1) Text_LoadSingleByteFonts(0x1ef);
        if (mode==2) Text_LoadFontsTo(0x1ef,buf,(int)bytes);
        size_t used=0;
        for (int j=0;j<18;j++) {
            const unsigned char *s=sheet(j/2,j%2);
            if (!raw[j] || (mode==1 && j%2)) { CHECK(!s); continue; }
            CHECK(s && pc_font_bytes(s)==lengths[j] && !memcmp(s,raw[j],lengths[j]));
            if (mode==2) CHECK(s==(unsigned char *)buf+used);
            used+=(lengths[j]+3)&~(size_t)3;
        }
        for (int i=0;i<4;i++) CHECK(!layout(i,raw[2*i]));
        Text_FreeFonts();
        CHECK(duel_live_bytes(2)==before && buf[bytes]==42);
        for (int j=0;j<18;j++) CHECK(!sheet(j/2,j%2));
    }
    free(buf);
    Text_LoadHalfWidthFonts(15);
    CHECK(lengths[11]>=4096 && !memcmp(gTextSettings.lc,raw[11],4096));
    for (int i=0;i<4;i++) CHECK(!memcmp(sheet(i,0),raw[2*i],lengths[2*i]));
    Text_FreeFonts();
    CHECK(duel_live_bytes(2)==before && !gTextSettings.lc);
    printf("16 EUR sheets, two missing, %zu bytes aligned\n",bytes);
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!packed());
    CHECK(!sheets());
    return 0;
}
