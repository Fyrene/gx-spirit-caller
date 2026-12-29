#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <nitro/types.h>
#include "script_camera.h"
static unsigned char host_vram[0xa4000];
_Alignas(4) static unsigned char host_io[16];
const PcScriptPools pc_script_pools={0};
static int frame;
static PcCameraScript *active;
typedef struct {int n,ev[96][6];} Trace;
static Trace trace;
static void record(int op,int a,int b,int c,int d,int e){
    int row[]={op,a,b,c,d,e};
    assert(trace.n<96);
    memcpy(trace.ev[trace.n++],row,sizeof row);
}
#define BANK(name,id) static void name(int x){record(id,x,0,0,0,0);}
BANK(GX_SetBankForLCDC,2)
BANK(GX_SetBankForBG,5)
BANK(GX_SetBankForTex,6)
BANK(GX_SetBankForTexPltt,7)
BANK(GX_SetBankForSubBG,8)
BANK(GX_SetBankForSubOBJ,9)
BANK(GX_SetBankForSubBGExtPltt,10)
BANK(GX_SetBankForSubOBJExtPltt,11)
BANK(GXS_SetGraphicsMode,13)
static void Screen_Reset(void){record(1,0,0,0,0,0);}
static void MIi_CpuClearFast(int x,void *p,int n){assert(p==host_vram);record(3,x,n,0,0,0);}
static void GX_DisableBankForLCDC(void){record(4,0,0,0,0,0);}
static void GX_SetGraphicsMode(int a,int b,int c){record(12,a,b,c,0,0);}
static void G3X_SetClearColor(int a,int b,int c,int d,int e){record(14,a,b,c,d,e);}
static int ScriptObject_RunCommand(char *o){
    assert(o==(char *)active);
    return *active->state.pc==0xf0000000;
}
static int pc_run_command(PcScriptState *s,const PcScriptPools *p){
    assert(p==&pc_script_pools);
    return ScriptObject_RunCommand((char *)s);
}
int ScriptObject_ReadOperand(void *o,int mode,int val){
    assert(o==active);record(15,mode,val,0,0,0);return val;
}
typedef struct {int used,start;unsigned *cmd;} Cursor;
static Cursor cursors[4];
unsigned Script_GetFrame(void){return frame;}
int Script_AllocMotionSlot(int now){
    for(int i=0;i<4;i++)if(!cursors[i].used){
        cursors[i]=(Cursor){1,now,NULL}; record(16,i,now,0,0,0);return i;
    }
    abort();
}
int Script_FreeMotionSlot(int i){assert(cursors[i].used);cursors[i].used=0;record(17,i,0,0,0,0);return 1;}
int *Script_GetMotionData(int i,int *start){
    assert(i>=0 && i<4 && cursors[i].used);
    *start=cursors[i].start;record(18,i,*start,0,0,0);return (int *)&cursors[i].cmd;
}
int pc_store_motion_cursor(int i,const void *p){memcpy(&cursors[i].cmd,p,sizeof(void *));return 1;}
/* SOURCE */
static int pairs;
static void tick(PcCameraScript *o){
    unsigned char before[16],after[16];
    Cursor prev[4],end[4];
    memcpy(before,host_io,16);memcpy(prev,cursors,sizeof prev);
    PcCameraScript copy=*o;
    active=&copy; trace=(Trace){0};
    int a=eur(&copy);
    Trace expected=trace;
    memcpy(after,host_io,16);memcpy(end,cursors,sizeof end);
    memcpy(host_io,before,16);memcpy(cursors,prev,sizeof prev);
    active=o;trace=(Trace){0};
    assert(Script_UpdateCamera(o)==a);
    assert(!memcmp(&expected,&trace,sizeof trace) && !memcmp(&copy,o,sizeof copy));
    assert(!memcmp(host_io,after,16) && !memcmp(cursors,end,sizeof end));
    pairs++;
}
int main(void){
    for(unsigned x=0;x<32768;x++){
        unsigned delay=(x&7)+1;
        unsigned data[]={0x20000000,0x21000000,0x22000000,0x80007fff,x,
            0x24000000,0x1000ff00,0x1234,0x23010000|delay,0xfffc0001,9,
            0x25010000|delay,0x10002000,0xff80,0x26010000|delay,0x00100018,16,
            0x27000000|((x>>3)&1),0x28000000|((x>>4)&3),
            0x29000000,(x&31)<<16|(x>>10),(x>>5&31)|((x>>10)<<16),
            0x23000002,0xfff00020,0xffc0,0xf0000000};
        PcCameraScript o={.state={.pc=data},.active=1};
        o.move_eye.id=o.move_target.id=o.move_offset.id=-1;
        memset(host_io,(int)x,16);
        memset(cursors,0,sizeof cursors);
        for(frame=0;frame<(int)delay+7;frame++){
            o.active=frame!=1 || (x&128);
            tick(&o);
            if(!frame)assert(o.move_eye.active && o.move_target.active && o.move_offset.active);
        }
        assert(*o.state.pc==0xf0000000 && o.color==x);
    }
    printf("paired camera frames %d\n",pairs);
}
