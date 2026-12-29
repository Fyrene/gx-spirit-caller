#include "script_motion.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
extern int Script_InitShared(int),Script_CountFrame(void),Script_SetSharedValue(unsigned,unsigned);
extern int *Script_GetMotionData(int,int *);
extern int eur_02022644(void *,void *,void *),eur_0202290c(void *,void *,void *);
typedef struct {
    PcMotionState state;
    PcMotionVector out;
    int result,offset,age,stored;
} Snapshot;
_Static_assert(sizeof(PcMotionState)==16 && sizeof(Snapshot)==44,"motion snapshot");
static int run(int eur,int mode,int command,int duration,int bank,int cancel,Snapshot *frames)
{
    unsigned words[6]={(bank<<20)|(command<<16)|(unsigned short)duration,
        bank?0x0020001f:0x7fff8000,bank?63:0xffff,0x20001,0,0};
    PcScriptState base={.pc=words};
    PcMotionState s={.vector={{30,-90,15}},.mode=mode,.id=-1,.rest=65};
    PcMotionVector out={{9,11,13}};
    Script_InitShared(1);
    Script_SetSharedValue(31,0x8001);
    base.values[0]=32767;
    base.values[31]=-721;
    int n=0;
    for(int tick=0;tick<10;tick++){
        int ret;
        if(tick && command==1 && cancel && tick==2){
            if(cancel==2)words[3]=0;
            if(cancel==3)words[3]=1;
            if(cancel==4)words[3]=0x10001;
            ret=eur?eur_02022644(&base,&s,&out):Script_RunMotionCommand(&base,&s,&out);
        } else if(tick && command==1){
            if(!s.active) break;
            ret=eur?eur_0202290c(&base,&s,&out):Script_UpdateMotion(&base,&s,&out);
        } else {
            ret=eur?eur_02022644(&base,&s,&out):Script_RunMotionCommand(&base,&s,&out);
        }
        int start=-1,stored=0;
        int *slot=Script_GetMotionData(1,&start);
        if(slot && s.active){
            unsigned *ptr=NULL;
            memcpy(&ptr,slot,sizeof ptr);
            if(ptr!=words) return -1;
            stored=1;
        }
        frames[n++]=(Snapshot){s,out,ret,(int)(base.pc-words),start,stored};
        if(!s.active && (command==1 || !ret)) break;
        Script_CountFrame();
    }
    return n;
}
int main(void)
{
    int calls=0,total=0;
    for(int mode=0;mode<2;mode++)for(int cmd=0;cmd<3;cmd++)
    for(int duration=-1;duration<=8;duration++)for(int bank=0;bank<3;bank++)
    for(int cancel=0;cancel<=(cmd==1 && duration!=0?4:0);cancel++){
        Snapshot a[10],b[10];
        int n=run(1,mode,cmd,duration,bank,cancel,a);
        int m=run(0,mode,cmd,duration,bank,cancel,b);
        if(n<=0 || n!=m || memcmp(a,b,n*sizeof *a)){
            fprintf(stderr,"mode=%d cmd=%d duration=%d bank=%d cancel=%d %d/%d\n",
                    mode,cmd,duration,bank,cancel,n,m);
            return 1;
        }
        calls++;total+=n;
    }
    PcScriptState base={0};
    PcMotionVector out={{9,11,13}},saved=out;
    PcMotionState s={.active=1,.id=255,.rest=65},old=s;
    Script_InitShared(1);
    if(eur_0202290c(&base,&s,&out) || memcmp(&out,&saved,sizeof out) || memcmp(&s,&old,sizeof s))return 1;
    if(Script_UpdateMotion(&base,&s,&out) || memcmp(&out,&saved,sizeof out) || memcmp(&s,&old,sizeof s))return 1;
    printf("%d motion paths, %d snapshots\n",calls,total);
}
