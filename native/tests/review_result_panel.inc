#include <stdio.h>
#define Link_GetKind solo_kind
#define NNS_G2dEntryOamManagerOam observe_part
#define Ov002_DrawResultLabel observe_label
#define Player_GetNextLevelExp threshold
#include "pc/menu/result.c"
#include "pc/menu/result_draw.c"
#include "records.h"
#include "card.h"
#include "pc/card_storage.h"
extern DuelCardTables *gCardData;
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {u8 a,b,c;} Coord;
int solo_kind(void){return 0;}
unsigned threshold(int n){return 1000u*(n+1);}
static struct {unsigned char parts[48][6];int labels[4][4],count,n;} trace;
int observe_part(void *mgr,const void *o,int n){
    CHECK(mgr==gOv002_BoardOamManager && trace.count<48 && n==1);
    memcpy(trace.parts[trace.count++],o,6);return 1;
}
void observe_label(int x,int y,int z,int s){
    CHECK(trace.n<4);int v[]={x,y,z,s};memcpy(trace.labels[trace.n++],v,sizeof v);
}
/* EUR */
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    DuelCardTables tables={0};
    gCardData=&tables;
    static unsigned char obj[sizeof host_obj_tiles],pal[sizeof host_palette];
    int runs=0,loads=0;
    for(int lang=0;lang<6;lang++){
        gSave.language=tables.language=lang;
        Text_SetLanguage(lang);
        Text_LoadHalfWidthFonts(0x26);
        for(int loaded=0;loaded<2;loaded++){
            if(loaded)GameText_Load(lang);
            for(int partner=0;partner<17;partner++){
                gSave.looks=partner<<20;
                PcMenu a={0},b={0};
                int live=duel_live_bytes(0);
                for(int pc=0;pc<2;pc++){
                    memset(host_obj_tiles,0xa5,sizeof obj);memset(host_palette,0xa5,sizeof pal);
                    if(!pc){
                        eur_init(&a);
                        memcpy(obj,host_obj_tiles,sizeof obj);memcpy(pal,host_palette,sizeof pal);
                    }else{
                        Ov002_InitDuelResults(&b);
                        CHECK(a.f5c==b.f5c && b.f5c>0 && !memcmp(obj,host_obj_tiles,sizeof obj));
                        CHECK(!memcmp(pal,host_palette,sizeof pal));
                    }
                    CHECK(duel_live_bytes(0)==live);
                }
                loads++;
                for(int i=0;i<2048;i++){
                    gSave.level=i%101;
                    gSave.experience=threshold(gSave.level)+(i%3==0?1:i%3==1?0:-997);
                    gSave.points=(i*9973u)%1000000;
                    if(partner){
                        SavedSpirit *p=gSave.spiritStates+partner-1;
                        p->level=i%3;p->points=i%512;
                    }
                    a.index=i%4;a.fade=i%17;a.count=7+i%90;
                    a.f3c=(i>>2)&1;a.scroll=(i*31)%(a.count*16-103);
                    memcpy(&b,&a,sizeof b);
                    memset(&trace,0,sizeof trace);eur_draw(&a);
                    unsigned char ref[sizeof trace];memcpy(ref,&trace,sizeof ref);
                    memset(&trace,0,sizeof trace);Ov002_DrawDuelResults(&b);
                    CHECK(!memcmp(&trace,ref,sizeof trace) && !memcmp(&a,&b,sizeof a));runs++;
                }
            }
            GameText_Free();
        }
        Text_FreeFonts();
    }
    printf("%d label loads, %d solo result frames\n",loads,runs);
}
