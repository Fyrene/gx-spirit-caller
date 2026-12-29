/* EUR script register, command, item and queue contracts. */
#include "game/scene2d.h"
#include "script_player.h"
#include "script_request.h"
#include "script_camera.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int Script_InitShared(int);
extern int Script_SetSharedValue(unsigned,unsigned),Script_GetSharedValue(int);
extern unsigned Script_GetFrame(void);
extern int Script_CountFrame(void),Rand_Next(void);
extern void *Script_GetSharedHandle(int),*Script_CreateSharedObject(const void *);
extern int Script_ReleaseSharedObject(void *),Script_ClearSharedObjects(void);
extern int Script_AllocMotionSlot(int),Script_FreeMotionSlot(int),Script_WriteMotionData(int,int *,int);
extern int *Script_GetMotionData(int,int *);
extern int LoadQueue_Reset(void);
static unsigned checks;
#define CHECK(expr) do { checks++; if (!(expr)) {fprintf(stderr,"%d %s\n",__LINE__,#expr);return 1;} } while(0)
static void unused(void *arg) { (void)arg; abort(); }

int main(void)
{
    unsigned cmds[PC_SCRIPT_PATHS]={0};
    for (unsigned seed=0;seed<65536;seed++) {
        gSharedState.frame=0x5abc0000|seed;
        CHECK(Script_InitShared(0) && !Script_GetFrame() && !Script_CreateSharedObject(cmds));
        unsigned s=seed;
        for (int j=0;j<4;j++) {
            s=s*214013u+2531011u;
            CHECK(Rand_Next()==(int)((s>>16)%32768));
            CHECK(Script_CountFrame() && Script_GetFrame()==(unsigned)j+1);
        }
        CHECK(Script_SetSharedValue(seed%32,seed+65536));
        CHECK(Script_GetSharedValue(seed%32)==(int)seed-(seed>=32768?65536:0));
    }
    CHECK(Script_InitShared(1));
    for (int i=0;i<32;i++) CHECK(!Script_GetSharedValue(i));
    for (int i=0;i<PC_SCRIPT_PATHS;i++) CHECK(Script_SetPath(i,&cmds[i]));
    for (int i=0;i<PC_SCRIPT_PATHS;i++) CHECK(Script_GetSharedHandle(i)==&cmds[i]);
    CHECK(!Script_SetPath(-1,cmds) && !Script_SetPath(PC_SCRIPT_PATHS,cmds));
    PcScriptState *c=Script_CreateSharedObject(cmds);
    CHECK(c && c->pc==cmds && !Script_CreateSharedObject(cmds+1));
    c->timer=4; c->values[31]=11; c->stack[3]=cmds+5;
    CHECK(Script_ReleaseSharedObject(c) && !Script_ReleaseSharedObject(c));
    CHECK(Script_CreateSharedObject(cmds+1)==c && c->pc==cmds+1 && !c->timer && !c->values[31] && !c->stack[3]);
    CHECK(Script_ClearSharedObjects() && !c->pc && Script_ClearSharedObjects());
    int matrix[12];
    for (int i=0;i<12;i++) matrix[i]=17-i*41;
    CHECK(Script_SetBillboardMatrix(matrix));
    matrix[0]=0;
    CHECK(pc_script_camera_matrix()[0]==17);
    for (int i=1;i<12;i++) CHECK(pc_script_camera_matrix()[i]==matrix[i]);
    CHECK(!Script_GetMotionData(0,NULL));
    for (int i=1;i<=255;i++) {
        int src[]={i,-i,i*11}, id=-1;
        CHECK(!Script_WriteMotionData(i,src,1) && Script_AllocMotionSlot(i+500)==i);
        for (int n=0;n<=3;n++) {
            CHECK(Script_WriteMotionData(i,src,n));
            int *v=Script_GetMotionData(i,&id);
            CHECK(v && id==i+500);
            for (int j=0;j<3;j++) CHECK(v[j]==(j<n?src[j]:0));
        }
    }
    CHECK(Script_AllocMotionSlot(999)==-1);
    for (int i=255;i>0;i-=2) CHECK(Script_FreeMotionSlot(i) && !Script_FreeMotionSlot(i));
    for (int i=1;i<=255;i+=2) CHECK(Script_AllocMotionSlot(i)==i && Script_GetMotionData(i,NULL)[1]==-i);
    for (int type=0;type<=2;type++) for (int mode=0;mode<=4;mode++) {
        PcRequestTarget t={.a=5,.b=7,.mode=3,.flag=1};
        Request r={.type=type,.a=5,.b=7,.sub=&t,.callback=unused,.arg=cmds};
        Query q={.id=cmds,.mode=mode};
        CHECK(!LoadQueue_AddOrReplace(&r));
        r.name[0]='A';
        CHECK(LoadQueue_AddOrReplace(&r));
        r.name[0]='B';
        CHECK(LoadQueue_AddOrReplace(&r) && !duel_pending(1));
        const Request *e=duel_pending(0);
        CHECK(e && e->name[0]=='B' && e->arg==cmds && e->sub==&t);
        CHECK(LoadQueue_CancelParts(&q));
        CHECK((type?t.a:e->a)==(mode==0||mode==1?-1:5));
        CHECK((type?t.b:e->b)==(mode==0||mode==2?-1:7));
        CHECK((mode==0||mode==3)?(!e->callback&&!e->arg):(e->callback==unused&&e->arg==cmds));
        CHECK(LoadQueue_Reset() && !duel_pending(0));
    }
    Request r={.name={'C'}};
    for (int i=0;i<143;i++) { r.a=i; CHECK(LoadQueue_AddOrReplace(&r)); }
    r.a=143;
    CHECK(!LoadQueue_AddOrReplace(&r));
    r.a=31; r.arg=cmds;
    CHECK(LoadQueue_AddOrReplace(&r) && duel_pending(31)->arg==cmds);
    CHECK(LoadQueue_Reset() && !duel_pending(0));
    printf("script checks=%u\n",checks);
    return 0;
}
