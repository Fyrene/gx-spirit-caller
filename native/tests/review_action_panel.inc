#define Touch_GetPoint current_point
#define Touch_GetStartPoint first_point
#define Touch_IsHeld held
#define Touch_IsPressed pressed
#define NNS_G2dEntryOamManagerAffine submit_matrix
#define NNS_G2dEntryOamManagerOam submit_sprite
#define Ov002_CanCancelFieldSelection extra
#define Ov002_AcquireActionButtonTiles lookup
#define Ov002_GetBoardPosition locate
#define CardText_HasMore more
#define pc_sprite_label label_width
#define GameText_Get action_text
#include "pc/menu/slider.c"
#include "pc/menu/actions.c"
#include "records.h"
#include "card.h"
#include "resources.h"
#include "bg_banks.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static int sx,sy,cx,cy,flags;
unsigned held(void){return flags&1;}
unsigned pressed(void){return flags&2;}
void current_point(int *x,int *y){*x=cx;*y=cy;}
void first_point(int *x,int *y){*x=sx;*y=sy;}
/* SLIDER */
static int sliders(void){
    struct F022afb8c_Self s={0};
    _Static_assert(sizeof s==4+sizeof(PcSliderState),"slider owner");
    int n=0;
    for(int dir=0;dir<2;dir++)for(int x=-1;x<=17;x++)for(int y=-2;y<151;y++)
    for(int mode=-2;mode<=3;mode++)for(flags=0;flags<4;flags++)for(int tick=0;tick<=16;tick++){
        s=(struct F022afb8c_Self){.f4=11,.f8=9,.f14=mode,.f18=40,.f1c=7,.f20=tick,
            .f24=tick!=1,.f28=16,.f2c=9,.f30=32,.f34=128,.f38=dir,.f3c=3+tick,.f40=3,.f44=19,.f48=5};
        sx=11+(tick==2?17:4);sy=13;
        cx=11+(dir?y:x);cy=9+(dir?x:y);
        PcSliderState p;
        memcpy(&p,&s.f4,sizeof p);
        CHECK(eur_slider(&s)==Ov002_HandleSliderTouch(&p));
        CHECK(!memcmp(&s.f4,&p,sizeof p));n++;
    }
    return n;
}
extern char data_ov002_022d1910[];
extern u8 host_palette[2048],extended_obj[2][8192];
static struct {unsigned char sprites[12][6];int n,m[4],label;} trace;
static char text[1];
char *action_text(int id){trace.label=id;return text;}
int label_width(char *p,unsigned off,int size,unsigned groups){
    CHECK(p==text && off==0x5c80 && size==12 && groups==3);return 57;
}
int submit_sprite(void *m,const void *o,int n){
    CHECK(m==gOv002_BoardOamManager && n==1 && trace.n<12);
    memcpy(trace.sprites[trace.n++],o,6);return 1;
}
uint16_t submit_matrix(void *m,const void *p){
    CHECK(m==gOv002_BoardOamManager);memcpy(trace.m,p,16);return flags&31;
}
int extra(int n){CHECK(!n);return flags&2;}
int more(void){return flags&4;}
int lookup(PcActions *s,int id){CHECK(id>=0 && id<3);s->age[id]=0;return 0x4080+id*2048;}
static unsigned short cursor;
void locate(PcMenuPoint *p,char *base,int side,int place,int index){
    CHECK(base==gOv002_BoardView && (side+2*place+64*index)==(cursor&16383));
    p->x=(flags*17)&255;p->y=(flags*29)%192;
}
#define NEXT ((int)((((unsigned char *)&gSave)[4]>>3)&3))
/* PANEL */
static int panels(void){
    _Static_assert(sizeof(struct Cache)==sizeof(PcActions) && sizeof gSave.playTime==4,"layout");
    CHECK((uintptr_t)data_ov002_022d1910+0x90==(uintptr_t)gOv002_BoardView+0x590);
    int n=0;
    for(flags=0;flags<256;flags++)for(int state=-1;state<2;state++)
    for(int count=1;count<=3;count++)for(int selected=-1;selected<count;selected++)
    for(int zoom=0;zoom<=8;zoom++)for(int delay=0;delay<3;delay++){
        cursor=(unsigned short)(n*37u);
        memcpy(data_ov002_022d1910+0x90,&cursor,2);
        gOv002_DuelScene.state=state;
        gOv002_DuelScene.focus=(flags>>3)&1;
        ((unsigned char *)&gSave)[4]=flags;
        gSharedState.frame=flags;
        PcActions p={.active=state>=0,.entries={0,1,2},.count=count,.selected=selected,.delay=delay,
                     .preference=flags%5,.pressed=(flags>>6)&1,.blink=flags%8,.width=57,.shrink=zoom};
        struct Cache s;
        memcpy(&s,&p,sizeof p);
        memset(&trace,0,sizeof trace);
        eur_panel(&s);
        unsigned char ref[sizeof trace];
        memcpy(ref,&trace,sizeof ref);
        memset(&trace,0,sizeof trace);
        Ov002_DrawActionMenu(&p);
        CHECK(!memcmp(&p,&s,sizeof p) && !memcmp(ref,&trace,sizeof trace));n++;
    }
    return n;
}
int main(int argc,char **argv){
    CHECK(argc==3 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    FILE *f=fopen(argv[2],"rb");
    CHECK(f);
    gSave.language=1;
    int live=duel_live_bytes(0);
    static unsigned char expected[2][0x40000],pal[2048],ext[2][8192];
    memset(expected,0xa5,sizeof expected);
    memset(host_obj_tiles,0xa5,sizeof expected);
    memcpy(pal,host_palette,sizeof pal);memcpy(ext,extended_obj,sizeof ext);
    for(int id=0;id<=11;id++){
        char path[32],actual[32];
        unsigned char data[2048];
        if(id<11){
            CHECK(fread(path,32,1,f)==1 && fread(data,2048,1,f)==1);
            CHECK(snprintf(actual,32,gOv002_ActionButtonPathFormat,names[id])>0 && !strcmp(path,actual));
        }else memset(data,0xa5,2048);
        for(int slot=0;slot<3;slot++){
            int off=0x4080+slot*2048;
            memcpy(expected[1]+off,data,2048);
            Ov002_LoadActionButtonTiles(NULL,slot,id);
            CHECK(!memcmp(expected,host_obj_tiles,sizeof expected) && duel_live_bytes(0)==live);
            CHECK(!memcmp(pal,host_palette,sizeof pal) && !memcmp(ext,extended_obj,sizeof ext));
            memset(expected[1]+off,0xa5,2048);memset(host_obj_tiles[1]+off,0xa5,2048);
        }
    }
    CHECK(!fclose(f));
    printf("36 action uploads, %d slider inputs, %d panels\n",sliders(),panels());
}
