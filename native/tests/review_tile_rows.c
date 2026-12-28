#include "game/ov000_story.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern u8 host_vram[],host_io[],host_obj_tiles[2][0x40000];
extern void Ov000_ClearName(void),Ov000_ClearText(void);
static unsigned char expected[0x20000];
#include "review_tile_dialog.inc"
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    int seen=0,labels=0;
    for(int engine=0;engine<2;engine++){
        unsigned limit=engine?0x20000:0x40000;
        for(unsigned offset=0;offset<limit;offset++){
            Label label={.engine=engine?ENGINE_SUB:ENGINE_MAIN,.tiles=offset};
            CHECK(Ov000_GetLabelTiles(&label)==(char *)host_obj_tiles[engine]+offset);
            labels++;
        }
    }
    for(int text=0;text<2;text++) for(int base=0;base<8;base++){
        host_io[0x100e]=base*4;
        int n=text?6144:1152;
        for(int at=0;at<=0x20000-base*0x4000-n;at+=32){
            gOv000_Story.window.textTiles=at;
            int dest=base*0x4000+(at?at:text?0x4a0:0x20);
            memset(expected,0x97,sizeof expected);
            memcpy(host_vram+0x80000,expected,sizeof expected);
            memset(expected+dest,0,n);
            if(text) Ov000_ClearText(); else Ov000_ClearName();
            CHECK(!memcmp(host_vram+0x80000,expected,sizeof expected));
            seen++;
        }
    }
    CHECK(!dialogue() && !colours());
    printf("%d label addresses and %d full sub BG checks\n",labels,seen);
}
