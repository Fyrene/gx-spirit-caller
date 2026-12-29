#include "font.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern void Text_LoadFonts(int);
extern void Text_FreeFonts(void);
extern void Text_LoadFontsTo(int,char *,int);

/* The first 64 entries of the SJIS 0x81 row straddle the 0x7f gap. */
static int storage(void) {
    for (int i=0;i<4;i++) {
        int n=8+i*2, len=n*n/2;
        char path[40];
        snprintf(path,sizeof path,"/font/fw_r%02d%02da.bin",n,n);
        const unsigned char *sheet=func_02006c0c(path,4,0);
        CHECK(sheet && card_length(sheet)>=64u*len);
        const unsigned char *cache[32];
        for (int j=0;j<64;j++) {
            int code=0x8140+j+(j>=63);
            const unsigned char *ptr=Text_GetFullWidthGlyph(code,n);
            CHECK(!memcmp(ptr,sheet+j*len,len) && ptr==Text_GetFullWidthGlyph(code,n));
            if (j<32) cache[j]=ptr;
            else CHECK(ptr==cache[j-32]);
        }
        Text_LoadFonts(1<<i);
        const unsigned char *full=gTextSettings.full[i];
        CHECK(full && pc_font_bytes(full)==card_length(sheet));
        for (int j=0;j<64;j++) {
            int code=0x8140+j+(j>=63);
            CHECK(Text_GetFullWidthGlyph(code,n)==full+j*len);
        }
        Text_FreeFonts();
        CHECK(Text_GetFullWidthGlyph(0x8180,n)==cache[31]);
        size_t bytes=card_length(sheet)+65536;
        char *buf=malloc(bytes);
        CHECK(buf);
        Text_LoadFontsTo(1<<i,buf,(int)bytes);
        CHECK(Text_GetFullWidthGlyph(0x8180,n)==gTextSettings.full[i]+63*len);
        Text_FreeFonts();
        free(buf);
    }
    puts("4 sizes, 256 cached and 256 resident glyphs");
    return 0;
}
/* Per-pixel calculation, independent of production 32-bit row packing. */
static void stamp(unsigned char *dst,int x,int y,int n,const unsigned char *src,int layer,int bank) {
    for (int j=0;j<n*n;j++) {
        unsigned v=(src[j/2]>>(4*(j%2)))&15;
        if (layer) v=v>=4;
        if (!v) continue;
        for (int dx=0;dx<=(layer==2?2:0);dx++) {
            int u=x+j%n+dx, r=y+j/n;
            int k=((r/8)*4+u/8)*64+(r%8)*8+u%8;
            if (bank>=0) dst[k]=(bank<<4)|v;
            else {
                int shift=(k%2)*4;
                dst[k/2]=(dst[k/2]&~(15<<shift))|(v<<shift);
            }
        }
    }
}
static int raster(void) {
    unsigned char expected[1024],actual[1024];
    char *tiles=(char *)actual;
    Text_LoadFonts(15);
    int count=0;
    for (int size=8;size<=14;size+=2)
    for (int sample=0;sample<28;sample++)
    for (int x=8;x<16;x++)
    for (int y=1;y<=8;y++)
    for (int mode=0;mode<6;mode++) {
        int row=(size-8)/2;
        int code='A'+sample;
        char text[8]={code,0};
        const unsigned char *src=gTextSettings.widths[row]+128+code*size*size/2;
        if (sample>=26) {
            int low=sample==26?0x41:0x42;
            text[0]=(char)0x81;
            text[1]=low;
            src=gTextSettings.full[row]+(low-0x40)*size*size/2;
        }
        Text_SetLanguage(mode==5 || sample<26);
        TextState t;
        Text_InitArea(&t,4,4);
        t.colour=(x+y)%16;
        gTextSettings.colour=5;
        memset(expected,0xa7,sizeof expected);
        memcpy(actual,expected,sizeof actual);
        if (mode==1) stamp(expected,x+1,y+1,size,src,1,-1);
        if (mode==2) for (int dy=-1;dy<=1;dy++) stamp(expected,x-1,y+dy,size,src,2,-1);
        stamp(expected,x,y,size,src,0,mode<3?-1:mode==3?5:(int)t.colour);
        switch (mode) {
        case 0: Text_Draw(&t,text,tiles,x,y,size); break;
        case 1: Text_DrawWithDropShadow(&t,text,tiles,x,y,size); break;
        case 2: Text_DrawWithOutline(&t,text,tiles,x,y,size); break;
        case 3: Text_Draw8bpp(&t,text,tiles,x,y,size); break;
        case 4: Text_Draw8bppWithPalette(&t,text,tiles,x,y,size); break;
        case 5: Text_DrawMixed8bppWithPalette(&t,text,tiles,x,y,size); break;
        }
        if (memcmp(expected,actual,sizeof actual)) {
            fprintf(stderr,"size%d sample%d x%d y%d mode%d\n",size,sample,x,y,mode);
            return 1;
        }
        count++;
    }
    printf("%d glyph buffers, 4bpp and 8bpp\n",count);
    Text_FreeFonts();
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!storage());
    CHECK(!raster());
    return 0;
}
