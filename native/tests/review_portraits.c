#include "pc/game/ov000_story.h"
#include "card.h"
#include <nitro/gx.h>
#include "resources.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern unsigned char host_obj_tiles[2][0x40000],extended_obj[2][8192];
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %d/%d %s\n",__LINE__,lang,id,#x);return 1;} } while(0)
static unsigned char ref[4][0x20000];
static unsigned word(const unsigned char *p){
    unsigned v;
    memcpy(&v,p,4);
    return v;
}

int main(int argc,char **argv){
    int lang=0,id=0;
    CHECK(argc==3 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[2],"rb");
    CHECK(f);
    GX_SetBankForSubOBJExtPltt(256);
    int baseline=duel_live_bytes(0);
    for(lang=0;lang<6;lang++){
        gSave.language=lang;
        CHECK(Ov000_InitPortraits());
        for(id=-1;id<=96;id++){
            char buffer[4][64],*names[]={buffer[0],buffer[1],buffer[2],buffer[3]};
            Ov000_WritePortraitPaths(id,names);
            unsigned size[4];
            for(int j=0;j<4;j++){
                char expected[64];
                CHECK(fread(expected,64,1,f)==1);
                char *s=names[j];
                if(*s=='/') s++;
                for(char *p=s;*p;p++) *p=tolower((unsigned char)*p);
                CHECK(!strcmp(s,expected));
                if(id<1||id>95) continue;
                CHECK(fread(size+j,4,1,f)==1 && size[j]>=48 && size[j]<=sizeof ref[j]);
                CHECK(fread(ref[j],size[j],1,f)==1);
            }
            if(id<1||id>95) continue;
            unsigned side=(lang+id)%2, dst=128+side*0xe000, pal=(side+1)*512;
            Portrait *p=gOv000_Portraits+side;
            unsigned bytes=word(ref[2]+40), off=word(ref[2]+44);
            unsigned colors=word(ref[3]+36);
            CHECK(bytes<=0xe000 && 24ull+off+bytes<=size[2] && 24ull+colors+512<=size[3]);
            memset(host_obj_tiles[1]+dst,0xa5,bytes);
            memset(extended_obj[1]+pal,0x5a,512);
            Ov000_LoadPortrait(p,id,512);
            CHECK(!memcmp(host_obj_tiles[1]+dst,ref[2]+24+off,bytes));
            CHECK(p->coloursWaiting && p->coloursFile && p->colours && !Ov000_InitPortraits());
            for(int i=0;i<512;i++) CHECK(extended_obj[1][pal+i]==0x5a);
            for(int j=0;j<2;j++)
                CHECK(p->loaded[j] && duel_block_length(p->loaded[j])>=size[j] &&
                      !memcmp(p->loaded[j],ref[j],size[j]));
            Ov000_SendPortraitColours(p);
            CHECK(!memcmp(extended_obj[1]+pal,ref[3]+24+colors,512));
            CHECK(!p->coloursWaiting && !p->coloursFile);
            CHECK(!Ov000_FreePortrait(p) && !Ov000_FreePortrait(p));
            CHECK(!p->loaded[0] && !p->loaded[1] && duel_live_bytes(0)==baseline);
        }
    }
    CHECK(fgetc(f)==EOF && !fclose(f));
    puts("2352 normalized paths, 570 portrait loads and deferred palette uploads");
    return 0;
}
