#include <stdio.h>
int read_island_points(void *points) {
    FILE *f=fopen("map.bin","rb");
    if(!f) return 0;
    int ok=fread(points,1,20,f)==20;
    fclose(f);
    return ok;
}
void island_report(int area,int x,int y,int sx,int sy,int mask) {
    fprintf(stderr,"island opened area=%d player=%d,%d scroll=%d,%d mask=%d\n",
            area,x,y,sx,sy,mask);
}
#include <stdlib.h>
#include <string.h>
extern void *func_02006c0c(const char *,int,int);
extern size_t card_length(const void *);
int load_area_paths(char **out) {
    static char names[5][48];
    FILE *f=fopen("area_paths.bin","rb");
    if (!f) return 0;
    int ok=fread(names,sizeof names,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    for (int i=0;i<5;i++) {
        if (!ok || names[i][47]) return 0;
        out[i]=names[i];
    }
    return 1;
}
int read_people(void *dst,int capacity) {
    void *p=func_02006c0c("Map/HitoObj.LZnanr",4,0);
    size_t n=p ? card_length(p) : 0;
    if (!n || n>(size_t)capacity) return 0;
    memcpy(dst,p,n);
    return (int)n;
}
void route_report(unsigned area,unsigned from,unsigned spot,unsigned goal,int length,int time) {
    fprintf(stderr,"navigation area=%u from=%u spot=%u goal=%u length=%d time=%d\n",
            area,from,spot,goal,length,time);
}
void *Memory_AllocForGroup(int size,int align,int flags) {
    if (size<=0 || align!=4 || flags) abort();
    void *ptr=malloc(size);
    if (!ptr) abort();
    return ptr;
}
void release_path_memory(void *ptr) { free(ptr); }
int load_map_areas(void *dst) {
    FILE *f=fopen("areas.bin","rb");
    if (!f) return 0;
    int ok=fread(dst,570,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
int load_picture_tables(void *places,const void *spots,void *directions,void *texts,void *names) {
    unsigned char check[80];
    FILE *f=fopen("pictures.bin","rb");
    if (!f) return 0;
    int ok=fread(places,48,1,f)==1 && fread(check,sizeof check,1,f)==1 &&
           fread(directions,20,1,f)==1 && fread(texts,6,1,f)==1 && fread(names,6,1,f)==1 &&
           fgetc(f)==EOF && !memcmp(check,spots,sizeof check);
    fclose(f);
    return ok;
}
void route_clock(int start,int cost,int end) {
    fprintf(stderr,"island clock start=%d cost=%d end=%d\n",start,cost,end);
}

_Alignas(8) unsigned char native_schedule[8*96*2*20],native_spirit[72],native_spot[4];
int load_placement(void) {
    FILE *f=fopen("placement.bin","rb");
    if (!f) return 0;
    int ok=fread(native_schedule,sizeof native_schedule,1,f)==1 &&
           fread(native_spirit,sizeof native_spirit,1,f)==1 &&
           fread(native_spot,sizeof native_spot,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
void report_placement(unsigned area,unsigned long long before,unsigned long long after,
                      unsigned shown,unsigned present,unsigned total) {
    fprintf(stderr,"placement area=%u rng=%llx->%llx shown=%u present=%u assigned=%u\n",
            area,before,after,shown,present,total);
}

int read_spot_paths(void *dst) {
    FILE *f=fopen("spot_paths.bin","rb");
    if (!f) return 0;
    int ok=fread(dst,48,50,f)==50 && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
void area_report(int area,int x,int y,int spot,int open,unsigned long long seed) {
    fprintf(stderr,"area opened area=%d player=%d,%d spot=%d buildings=%x rng=%llx\n",area,x,y,spot,open,seed);
}

/* The two legacy accessors are shared by the first two chapters. */
extern char *func_0201b75c(void);
extern unsigned func_0201b7e0(void *);
int *story_place_bits(void) { return (int *)func_0201b75c(); }
int story_trigger(int *p) { return (int)func_0201b7e0(p); }

// Standalone clock for polled single-instrument ADPCM effects, no audio output.
static const struct { unsigned timer,samples; } waves[256]={
#include "build/effect.inc"
extern int func_02037208(int,int,int,int);

int effect_begin(int id,int b,int c,int d) {
    if ((unsigned)id>=256 || !waves[id].timer || b!=-1 || c || d!=1)
        return trigger_missing("effect format");
    if (!initialized) {
        for (int i=0;i<28;i++) gSoundEntries[i].state=-1;
        initialized=1;
    }
    for (int i=0;i<28;i++) if (gSoundEntries[i].state<0) {
        func_02037208(id,b,c,d);
        gSoundEntries[i]=(Effect){.handle=i+1,.id=0x9300000u|id,.alias=id,.state=i,.flags=0x4000};
        clocks[i].samples=waves[id].samples;
        clocks[i].ticks=0;
        clocks[i].timer=waves[id].timer;
        return 1;
    }
    return trigger_missing("effect pool full");
}
int effect_stop(unsigned id,int duration) {
    if (duration || id>=256) return trigger_missing("effect fade");
    Effect *e=Sound_FindEntry(id);
    if (!e) return 0;
    e->state=-1;
    return 1;
}
void effect_step(void) {
    if (!initialized) return;
    for (int i=0;i<28;i++) {
        Effect *e=gSoundEntries+i;
        if (e->state<0) continue;
        // Sound_UpdatePlayback defers pitch until after the start request.
        if (e->flags&0x4000) { e->flags&=~0x4000; continue; }
        if (Sound_StepLinearRamp(&e->anim))
            NNS_SndPlayerSetTrackPitch(&e->handle,65535,e->base=e->anim.current>>8);
        clocks[i].ticks+=263*2130/2;
        unsigned count=clocks[i].ticks/clocks[i].timer;
        clocks[i].ticks%=clocks[i].timer;
        if (count>=clocks[i].samples) e->state=-1;
        else clocks[i].samples-=count;
    }
}

void effect_trace(int tick,int id) {
    Effect *e=Sound_FindEntry(id);
    if (e) fprintf(stderr,"effect-state %d %u %u %d %d %d %d\n",tick,e->alias,
        e->flags,e->anim.current,e->anim.target,e->anim.frames_left,e->base);
}
void report_radar(int tick,int slot,int x,int y,int signal,int timer) {
    fprintf(stderr,"radar-state %d %d %d %d %d %d\n",tick,slot,x,y,signal,timer);
}
