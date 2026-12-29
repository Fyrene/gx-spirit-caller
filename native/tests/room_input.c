/* Device inputs and sound requests are recorded only in this test target. */
#include "game/ov012_core.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) {fprintf(stderr,"room input failure %d\n",__LINE__);exit(1);} } while(0)
Keys gKeys;
static int x,y,released,sound;
u32 Touch_IsReleased(void) { return released; }
void Touch_GetPoint(int *a,int *b) { *a=x; *b=y; }
int Sound_PlayEffect(int id,int b,int c,int d) {
    CHECK(sound==-1 && b==-1 && c==0 && d==1);
    sound=id;
    return id;
}
static unsigned char expected[256*192];
_Alignas(8) static unsigned char file[26980];
/* A single resource, read from the verified private input fixture. */
static int live;
static unsigned now,planes,display;
static char pathName[48];
static unsigned size;
static u8 bank[9][52000];
static int current;
unsigned SysWork_GetTime(void) { return now; }
void GX_SetGraphicsMode(unsigned mode,unsigned bg,unsigned three) {
    CHECK(mode==1 && !bg && !three);
    display=mode;
}
void Ov000_ShowPlanes(int screen,int value) { CHECK(screen==0); planes|=value; }
size_t host_size(const void *p) { CHECK(p==bank[current]); return size; }
#include "../scroll_bg.h"
int GraphicsLoad_Init(GraphicsLoadRequest *load) { return func_0201d47c(load); }
int GraphicsLoad_Run(GraphicsLoadRequest *load) {
    CHECK(load->layer==(current<3 ? LAYER_BG1 : LAYER_BG0));
    CHECK(load->extendedSlot==(current<3 ? 3 : 2));
    CHECK(scroll_upload(load));
    return 1;
}
void Memory_Free(void *p) { CHECK(live && p==bank[current]); live=0; }
void *File_Load(const char *path,int align,int flags) {
    if (*pathName) {
        CHECK(!strcmp(path,pathName) && align==4 && flags==0 && !live);
        live=1;
        return bank[current];
    }
    CHECK(!strcmp(path,"/MyRoom/RoomAtari.LZ5bg") && align==4 && flags==0 && !live);
    live=1;
    return file;
}
void Memory_FreeBlock(void *p) {
    CHECK(live && p==file);
    live=0;
}
int main(void) {
    FILE *f=fopen("build/room-abi/input.bin","rb");
    unsigned char next[6][4],outlines[6];
    CHECK(f && fread(next,1,24,f)==24 && fread(outlines,1,6,f)==6);
    CHECK(fread(expected,1,sizeof expected,f)==sizeof expected);
    CHECK(fread(file,1,sizeof file,f)==sizeof file && fgetc(f)==EOF);
    fclose(f);
    CHECK(!memcmp(gOv012_ButtonSizes.outlines.animations,outlines,6));
    Room *r=&gOv012_Room;
    r->view=VIEW_ROOM;
    Ov012_LoadHitMap();
    CHECK(live && r->hitMap==file);
    Ov012_LoadHitMap();
    CHECK(r->hitMapTiles==file+1624);
    int pos[7]={0};
    for (int i=0;i<256*192;i++) {
        CHECK(Ov012_GetObjectAt(i%256,i/256)==expected[i]);
        pos[expected[i]]=i;
    }
    const unsigned directions[]={KEY_UP,KEY_DOWN,KEY_RIGHT,KEY_LEFT};
    for (int id=1;id<=6;id++) {
        for (int k=0;k<4;k++) {
            r->object=id;
            gKeys.pressed=directions[k];
            sound=-1;
            Ov012_ReadInput();
            CHECK(r->object==next[id-1][k] && sound==SOUND_CURSOR);
        }
        for (int mode=0;mode<4;mode++) {
            r->object=id;
            r->outline=r->step=0;
            released=mode!=0;
            r->buttons[0].state=mode==3 ? BUTTON_PRESSED : BUTTON_IDLE;
            int i=pos[mode==2 ? 0 : id];
            x=i%256; y=i/256;
            gKeys.pressed=mode ? 0 : KEY_A;
            sound=-1;
            Ov012_ReadInput();
            CHECK(r->step==(mode<2) && r->outline==(mode<2));
            CHECK(sound==(mode>=2 ? -1 : id==OBJECT_DOOR ? SOUND_DOOR : SOUND_DECIDE));
        }
        released=0;
        r->buttons[0].state=BUTTON_IDLE;
    }
    Ov012_FreeHitMap();
    CHECK(!live);
    f=fopen("build/room-abi/layers.bin","rb");
    CHECK(f);
    for (current=0;current<9;current++) {
        CHECK(fread(pathName,1,48,f)==48 && !pathName[47] && fread(&size,4,1,f)==1);
        CHECK(size<=sizeof bank[0] && fread(bank[current],1,size,f)==size);
        if (current<3) {
            now=current==0 ? 0x8f : current==1 ? 0x90 : 0xc0;
            Ov012_LoadBackground(VIEW_ROOM);
        } else {
            planes=display=0;
            r->highlight=File_Load(gOv012_HighlightPaths.paths[current-3],4,0);
            Ov012_LoadHighlight();
            CHECK(!r->highlight && planes==PLANE_BG0 && display==1);
        }
        CHECK(!live);
        ScrollBG *bg=&scrolling[0][current<3 ? 1 : 0];
        CHECK(bg->map && bg->width==32 && bg->height==24);
        for (int i=0;i<256*192;i++) {
            u16 expectedColour,colour=65535;
            CHECK(fread(&expectedColour,2,1,f)==1);
            scroll_sample(bg,i%256,i/256,&colour);
            CHECK(expectedColour==colour);
        }
    }
    CHECK(fgetc(f)==EOF);
    fclose(f);
    puts("OK 3 room backgrounds and 6 highlight layers compared to separately decoded EUR files");
    puts("OK 49152 room pixels, 24 EUR directions, 24 key, touch, mismatch and mail cases");
}
