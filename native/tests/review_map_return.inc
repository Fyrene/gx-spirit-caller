#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/ov011_core.h"
#include "affine.c"
u8 host_io[0x2000];
int duel_owns_transfer(const void *p,size_t n){(void)p;(void)n;return 0;}
const ZoomCentres gOv011_ZoomCentres={{/* CENTRES */}};
static struct { int flags; } camera;
#define gOv000_DefaultCamera camera
#define data_ov011_021d4000 scene
static MapScene scene;
static int planes,moving,area_spot,hidden,visible,calls;
static int ignore(void){return 0;}
static int update(void){if(gOv011_Map.step==STEP_READY || gOv011_Map.step==STEP_SCRIPT)Ov011_UpdateChoice();
    else Ov011_UpdateViewChange();
    return 0;}
static int changed;
static void build_matrix(int a,int b,int angle,int *m){
    assert(a==b && !angle);
    m[0]=m[3]=((1LL<<44)/a+0x80000)>>20;m[1]=m[2]=0;
    changed=1;
}
#define SpriteList_MakeMatrix build_matrix
#define BG3_AFFINE 0x04000030
#define Ov000_HidePlanes(a,v) (planes&=~(v))
#define Ov000_ShowPlanes(a,v) (planes|=(v))
#define Ov011_UpdateArrival update
#define Ov011_UpdateChoosing update
#define Ov000_IsWindowMoving() moving
#define Ov011_GetHitMapColour(x,y) ((void)(x),(void)(y),area_spot)
#define Touch_GetPoint(x,y) (*(x)=0,*(y)=0)
#define File_Load(...) ((void *)&scene)
#undef PLAY_SOUND
#define PLAY_SOUND(x) ignore()
#undef SINE
#define SINE(x) ((x)>>2)
static void eur_zoom(int t){
    MapWork *m=&gOv011_Map;
    /* Unknown pivot for zero highlight. Do not index before the array.
       At identity its contribution cancels, otherwise mark all four words unknown. */
    if(t && (!m->highlight || m->highlight>AREAS)){
        assert(!(planes&PLANE_BG3));memset(host_io+0x30,0x55,16);return;
    }
    int scale=4096+10*(t+(t*t+2048)/4096);
    int q=((1LL<<44)/scale+0x80000)>>20;
    int x=t?gOv011_ZoomCentres.centres[m->highlight-1][0]:0;
    int y=t?gOv011_ZoomCentres.centres[m->highlight-1][1]:0;
    int sx=m->scroll.x>>12,sy=m->scroll.y>>12;
    int words[]={q>>4,(q>>4)<<16,(4096*x+(sx-x)*q)>>4,(4096*y+(sy-y)*q)>>4};
    memcpy(host_io+0x30,words,16);
}
/* SOURCE */
typedef struct {int words[4],view,step,timer,planes,choice;} Frame;
int main(void){
    Frame expected[64];
    for(int phase=0;phase<=1;phase++)for(int area=1;area<=5;area++)
    for(area_spot=0;area_spot<=12;area_spot++)for(int wait=0;wait<5;wait++)
    for(int pending=0;pending<2;pending++)for(int scroll=-2;scroll<=2;scroll++){
        for(int pass=0;pass<2;pass++){
            memset(&scene,0,sizeof scene);memset(host_io,0,sizeof host_io);
            MapWork *m=&gOv011_Map;
            m->phase=phase;m->area=area;planes=PLANE_BG3;
            Ov011_OpenView(VIEW_AREA);assert(!(planes&PLANE_BG3));
            Ov011_LeaveArea();m->newHighlight=pending;
            if(phase==PHASE_ARRIVAL){m->goalStep=GOAL_WAIT_FOR_ISLAND;m->goalArea=area%5+1;}
            int first=-1;
            for(int f=0;f<42;f++){
                m->scroll.x=(scroll*100+f)*4096+1;m->scroll.y=(scroll*80-f)*4096+255;
                moving=f<15+wait;changed=0;
                if(pass)Ov011_UpdateMap();else eur_map();
                Frame now={.view=m->view,.step=m->step,.timer=m->viewTimer,.planes=planes,.choice=m->highlight};
                if(planes&PLANE_BG3){
                    assert(m->view==VIEW_ISLAND && !m->viewTimer && m->step!=STEP_ZOOM_OUT);
                    if(first<0)first=f;
                    if(pass){assert(changed);visible++;}
                    memcpy(now.words,host_io+0x30,16);
                }else if(pass){
                    if(m->view==VIEW_AREA || (m->step==STEP_ZOOM_OUT&&!m->highlight))assert(!changed);
                    hidden++;
                }
                if(!pass)expected[f]=now;
                else{assert(!memcmp(&expected[f],&now,sizeof now));calls++;}
            }
            assert(first==28+wait);
        }
    }
    printf("%d paired frames, %d hidden and %d visible\n",calls,hidden,visible);
}
