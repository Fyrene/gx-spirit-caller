#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/ov011_core.h"
static struct { int flags; } camera;
#define gOv000_DefaultCamera camera
#define data_ov011_021d4000 scene
static MapScene scene;
typedef struct { int n, v[64]; } Trace;
static Trace trace;
static int zoom, response;
static int observe(int id,int arg) {
    assert(trace.n<=62);
    trace.v[trace.n++]=id;
    trace.v[trace.n++]=arg;
    return response;
}
static void observe_zoom(int timer) {
    assert(!zoom && timer==gOv011_Map.viewTimer);
    zoom=trace.n;
}
/* SOURCES */
int main(void) {
    int area=0, out=0, match=0;
    for(int view=0;view<2;view++)
    for(int phase=0;phase<2;phase++)
    for(int step=0;step<=STEP_GO_TO_GOAL;step++)
    for(int highlight=0;highlight<=5;highlight++)
    for(int timer=0;timer<=512;timer++)
    for(response=0;response<=1;response++){
        gOv011_Map.view=view; gOv011_Map.step=step; gOv011_Map.phase=phase;
        gOv011_Map.highlight=highlight; gOv011_Map.viewTimer=timer;
        camera.flags=zoom=0;
        memset(&trace,0,sizeof trace);
        assert(eur_map()==response && camera.flags==64 && zoom);
        int point=zoom;
        Trace expected=trace;
        camera.flags=zoom=0;
        memset(&trace,0,sizeof trace);
        assert(Ov011_UpdateMap()==response && camera.flags==64);
        assert(!memcmp(&expected,&trace,sizeof trace));
        if(view==VIEW_AREA){assert(!zoom); area++;}
        else if(step==STEP_ZOOM_OUT&&!highlight){assert(!zoom); out++;}
        else {assert(zoom==point); match++;}
    }
    printf("zoom equal %d, omitted area %d, omitted zoom out %d\n",match,area,out);
}
