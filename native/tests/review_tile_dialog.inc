#include <nitro/gx.h>
#include "card.h"
#include "resources.h"
extern u8 host_palette[2048],extended_obj[2][8192];
static int colours(void){
    GX_SetBankForOBJExtPltt(32);
    GX_SetBankForSubOBJExtPltt(256);
    int before=duel_live_bytes(0),runs=0;
    for(int engine=0;engine<2;engine++) for(int ext=0;ext<2;ext++){
        unsigned limit=ext?8192:512;
        for(unsigned size=32;size<=512;size*=2) for(unsigned off=0;off+size<=limit;off+=32){
            unsigned char *data=Memory_AllocForGroup(size,4,0);
            unsigned char main[2048],extra[2][8192];
            memset(main,0x52,sizeof main);
            memset(extra,0xb7,sizeof extra);
            memcpy(host_palette,main,sizeof main);
            memcpy(extended_obj,extra,sizeof extra);
            for(unsigned k=0;k<size;k++) data[k]=(k+off*3+engine+17)&255;
            memcpy((ext?extra[engine]:main+512+1024*engine)+off,data,size);
            PaletteData p={0,ext,size,data};
            Portrait src={.colours=&p,.coloursFile=data,.coloursWaiting=1,
                .layer=engine?LAYER_DB_OBJ:LAYER_OBJ,.paletteOffset=off,.paletteSize=size};
            Ov000_SendPortraitColours(&src);
            CHECK(!src.coloursWaiting && !src.coloursFile && duel_live_bytes(0)==before);
            src.colours=NULL;
            Ov000_SendPortraitColours(&src);
            CHECK(!memcmp(main,host_palette,sizeof main) && !memcmp(extra,extended_obj,sizeof extra));
            runs++;
        }
    }
    printf("%d palette transfers and idle callbacks\n",runs);
    return 0;
}
static int dialogue(void){
    StoryWindow *w=&gOv000_Story.window;
    char text[16]="AB";
    gSave.language=1;
    Text_LoadFonts(0x80);
    int cases=0;
    for(int base=0;base<7;base++) for(int shift=0;shift<3;shift++){
        host_io[0x100e]=base<<2;
        host_io[0x100f]=31;
        char *tiles=(char *)host_vram+0x80000+base*0x4000;
        unsigned short *map=(unsigned short *)(host_vram+0x80000+31*2048);
        CHECK(Layer_GetMap(LAYER_DB_BG3)==(void *)map && Layer_GetTiles(LAYER_DB_BG3)==tiles);
        w->textTiles=shift*2048;
        int offset=shift?shift*2048:32;
        memset(tiles+offset-1,0x51,1154);
        w->nameColour=15;
        Ov000_DrawName(text);
        CHECK(w->name==text && tiles[offset-1]==0x51 && tiles[offset+1152]==0x51);
        CHECK(memcmp(tiles+offset,(char[1152]){0},1152));
        for(int i=0;i<36;i++) CHECK(map[481+i%12+32*(i/12)]==offset/32+i);
        Ov000_DrawName(NULL);
        CHECK(!memcmp(tiles+offset,(char[1152]){0},1152));
        offset=shift?shift*2048:0x4a0;
        for(int style=WINDOW_NAMED;style<=WINDOW_CENTRED;style++) for(int wait=0;wait<2;wait++){
            int named=style==WINDOW_NAMED,width=named?28:32,start=named?577:704;
            w->style=style;
            Ov000_DrawText(text,wait);
            CHECK(w->textState.tiles==tiles+offset && w->textState.rest==text);
            CHECK(w->textState.width==(u32)width && w->waitsForKey==wait);
            for(int i=0;i<width*6;i++) CHECK(map[start+i%width+32*(i/width)]==offset/32+i);
            memset(tiles+offset,0x51,6144);
            Ov000_DrawText(NULL,wait);
            CHECK(!memcmp(tiles+offset,(char[6144]){0},6144));
            cases++;
        }
    }
    Text_FreeFonts();
    printf("%d dialogue layouts\n",cases);
    return 0;
}
