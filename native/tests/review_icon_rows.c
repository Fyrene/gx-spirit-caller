#include "deck/game/ov006_core.h"
#include "card.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern u8 host_vram[],host_io[],host_palette[];
static u8 bank[0x20000],pal[2048];
static unsigned word(const void *p){unsigned v;memcpy(&v,p,4);return v;}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && pc_deck_load_tables());
    int (*const loader[])(ListPage *,int,int)={Ov006_LoadAttributeIcon,Ov006_LoadTypeIcon,Ov006_LoadSpellTrapIcon};
    const int count[]={9,21,6},addr[]={0x21cb60c,0x21cb680,0x21cb5f4};
    const char *names[]={"attr","type","icon"};
    static u8 raw[0x21cddc0-0x21cb5f4];
    CHECK(card_overlay_data(6,0x21cb5f4-0x21b2280,raw,sizeof raw));
    GXS_SetGraphicsMode(0);
    int seen=0,start=duel_live_bytes(0);
    for(int g=0;g<3;g++) for(int i=1;i<=count[g];i++){
        const char *fmt=(char *)raw+(0x21cdd78-0x21cb5f4)+g*24;
        char format[32],path[32];
        snprintf(format,sizeof format,"/duel2d/%s16_%%s.LZ5bg",names[g]);
        CHECK(!strcmp(fmt,format));
        unsigned pos=word(raw+(addr[g]-0x21cb5f4)+i*4)-0x21cb5f4;
        CHECK(pos<sizeof raw && memchr(raw+pos,0,sizeof raw-pos));
        int n=snprintf(path,sizeof path,format,(char *)raw+pos);
        CHECK(n>0 && n<32 && !strcmp(path,pc_deck_icon_path(g,i)));
        u8 *f=File_Load(path,4,0);
        CHECK(f && card_length(f)>=44 && !memcmp(f+16,"PALT",4));
        size_t bg=16u+word(f+20);
        CHECK(bg>=60 && bg+28<=card_length(f) && !memcmp(f+bg,"BGDT",4));
        unsigned bytes=word(f+bg+24);
        size_t source=bg+28+((word(f+bg+12)+3u)&~3u);
        CHECK(bytes && bytes<=128 && source+bytes<=card_length(f));
        for(int row=0;row<4;row++) for(int base=0;base<=6;base+=3){
            host_io[0x100e]=base<<2;
            memset(bank,0xa5,sizeof bank);
            memset(pal,0x97,sizeof pal);
            memcpy(host_vram+0x80000,bank,sizeof bank);
            memcpy(host_palette,pal,sizeof pal);
            int off=base*0x4000+((g?845:829)+4*row)*32;
            memcpy(bank+off,f+source,bytes);
            memcpy(pal+1024+((g?9:5)+row)*32,f+28,32);
            CHECK(loader[g](NULL,i,row));
            CHECK(!memcmp(bank,host_vram+0x80000,sizeof bank) && !memcmp(pal,host_palette,sizeof pal));
            memset(bank+off,0,128);
            CHECK(loader[g](NULL,0,row));
            CHECK(!memcmp(bank,host_vram+0x80000,sizeof bank) && !memcmp(pal,host_palette,sizeof pal));
            seen++;
        }
        Task_Invoke(f);
    }
    CHECK(duel_live_bytes(0)==start);
    printf("%d icon row uploads and clears\n",seen);
}
