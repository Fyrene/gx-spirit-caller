#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/ov000_story.h"
Story gOv000_Story;
static unsigned BG_OFFSETS[2],events;
static u16 tiles[1024];
#undef SINE
#undef COSINE
#define SINE(x) ((x)>>2)
#define COSINE(x) (4096-((x)>>2))
#define Layer_GetMap(x) tiles
#define Ov000_HidePlanes(a,b) (events|=1)
#define Ov000_AddBrightPlanes(a,b) (events|=2)
#define Ov000_RemoveBrightPlanes(a,b) (events|=4)
#define Ov000_SetBrightness(a,b) (events|=(unsigned)(b)<<16)
#define Ov000_SetBackgroundBlend() (events|=8)
#define Ov000_LoadChosenBackground() (events|=16)
#define Ov000_LoadBackgroundPalette() (events|=32)
#define Ov000_TurnHue() (events|=64)
#define Ov000_SwingColours(a,b,c,d) (events|=128)
#undef Fill32
#define Fill32(v,p,n) memset(p,v,n)
#include "../src/overlay000/Ov000_ClearBackground.c"
#include "../src/overlay000/Ov000_ChangeBackground.c"
/* SOURCE */
int main(void){
    Background *s=&gOv000_Story.background;
    memset(s,255,sizeof *s);
    Ov000_ClearBackground();
    assert(s->change==CHANGE_NONE);
    unsigned runs=0;
    for(int state=0;state<2;state++)for(int t=0;t<256;t++)
    for(int e=0;e<16;e++)for(int mask=0;mask<16;mask++)for(int pattern=0;pattern<6;pattern++){
        memset(s,0,sizeof *s);
        s->picture=1;s->variant=2;s->partOfDay=3;
        s->change=state;s->time=t;s->effect=e;
        s->wipeTime=pattern?t:0;s->wipePattern=pattern?pattern-1:0;s->wipeUncovers=t&1;
        Ov000_ChangeBackground(mask&2?255:2,mask&1?(mask&4?255:1):0,mask&8?31:3);
        assert(s->change==(unsigned)state);
        Background before=*s;events=0;
        reference();
        Background after=*s;unsigned expected=events;
        assert(!(expected&32) && s->change<=CHANGE_DARK);
        *s=before;events=0;
        native_frame();
        assert(events==expected && !memcmp(s,&after,sizeof after));
        runs++;
    }
    /* Positive control. Only observe the call, never format a palette path. */
    memset(s,0,sizeof *s);events=0;s->change=CHANGE_WHITE;
    native_frame();assert(events&32);
    printf("%u background steps, no reachable palette request\n",runs);
}
