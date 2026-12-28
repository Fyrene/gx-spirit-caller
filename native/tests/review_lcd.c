#include "controls.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern unsigned char gSharedState[],gKeys[];
extern void pc_touch_sample(int touched,int x,int y);

/* The original sampler consumes exactly one successful two-word sample.
 * Feed it the coordinates independently from the host request/response. */
#define data_02103d74 reference
#define Touch_Update sample_reference
#define TP_RequestSamplingAsync request
#define TP_WaitRawResult wait_sample
#define TP_GetCalibratedPoint identity
#include "../../src/main/Touch_Update.c"
#undef TP_GetCalibratedPoint
#undef TP_WaitRawResult
#undef TP_RequestSamplingAsync
#undef Touch_Update
#undef data_02103d74
State reference;
extern State data_02103d74;
extern void TP_RequestSamplingAsync(void);
extern int TP_WaitRawResult(Touch *);
extern void TP_GetCalibratedPoint(Touch *,const Touch *);
static Touch offered,latched;
void request(void) { latched=offered; }
int wait_sample(Touch *out) { *out=latched; return 0; }
void identity(Touch *out,const Touch *in) { *out=*in; }

/* EUR Keys_Update after reading the two key ports with the lid open.
 * gKeys.current and gSharedState.current are the very same halfword. */
static void reference_keys(PcKeys *s,uint16_t held) {
    uint16_t current,previous;
    s->previous=s->current;
    uint16_t buttons=(~held)&0x03ff, extra=(~held)&0x2c00;
    s->current=((buttons|extra)^0x2fff)&0x2fff;
    current = s->current;
    previous = s->previous;
    s->pressed = current & (current ^ previous);
    s->repeat = s->pressed;
    s->rapid = s->pressed;
    if (current != previous) {
        s->repeat_count = 0;
        s->rapid_count = 0;
        return;
    }
    s->repeat_count++;
    if (s->repeat_count >= 20) {
        s->repeat_count -= 6;
        s->repeat |= current;
    }
    s->rapid_count++;
    if (s->rapid_count >= s->rapid_delay) {
        s->rapid_count -= s->rapid_rate;
        s->rapid |= s->current;
    }
}

static int keys(void){
    CHECK(sizeof(PcKeys)==16 && (uintptr_t)gKeys-(uintptr_t)gSharedState==0xb00);
    for(unsigned i=0;i<65536;i++){
        PcKeys expected={(uint16_t)~i,(uint16_t)(i&0x2fff),1,2,3,(uint16_t)i,(uint16_t)~i,0,0};
        unsigned char *p=gSharedState+0xb50;
        p[-1]=0x9e;
        p[16]=0x71;
        memcpy(p,&expected,16);
        Keys_SetFastRepeat(256+(int)(i>>8),(int)i-256);
        expected.rapid_delay=i>>8;
        expected.rapid_rate=i;
        CHECK(!memcmp(p,&expected,16));
        for(int step=0;step<4;step++) {
            uint16_t held=step<2?i:~i;
            reference_keys(&expected,held);
            duel_keys_update(held);
            PcKeys result=pc_read_keys();
            CHECK(!memcmp(&expected,&result,16) && !memcmp(p,&result,16));
            CHECK(p[-1]==0x9e && p[16]==0x71);
        }
    }
    return 0;
}
static int touch(void){
    Touch_Init();
    for(int y=0;y<192;y++)for(int x=0;x<256;x++){
        Touch raw,point;
        pc_touch_sample(1,x,y);
        TP_RequestSamplingAsync();
        pc_touch_sample(0,255-x,191-y);
        CHECK(!TP_WaitRawResult(&raw));
        TP_GetCalibratedPoint(&point,&raw);
        CHECK(point.x==x && point.y==y && point.touch==1 && !point.extra);
        for(int phase=0;phase<3;phase++){
            offered=(Touch){x,y,phase!=2,0};
            sample_reference();
            pc_sample_controls(0,offered.touch,x,y);
            CHECK(!memcmp(&reference,&data_02103d74,sizeof reference));
            CHECK(Touch_IsHeld()==reference.held && Touch_IsPressed()==reference.down);
            CHECK(Touch_IsReleased()==reference.up && Touch_IsHeldRaw()==reference.touch);
            int a,b;
            Touch_GetPoint(&a,&b);
            CHECK(a==reference.x && b==reference.y);
            Touch_GetStartPoint(&a,&b);
            CHECK(a==reference.downx && b==reference.downy);
            Touch_GetReleasePoint(&a,&b);
            CHECK(a==reference.upx && b==reference.upy);
        }
    }
    return 0;
}
int main(void){
    CHECK(!keys() && !touch());
    puts("65536 repeat settings, 262144 key ticks, 49152 latched samples and 147456 touch ticks");
    return 0;
}
