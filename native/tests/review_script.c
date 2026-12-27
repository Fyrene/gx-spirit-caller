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
extern void *func_02022290(int),*func_02021c30(const void *);
extern int func_02021cbc(void *),func_02021bac(void);
extern int func_02022540(int),func_02022580(int),func_020225b4(int,int *,int);
extern int *func_02022608(int,int *);
extern int func_02023188(void);
static unsigned checks;
#define CHECK(expr) do { checks++; if (!(expr)) {fprintf(stderr,"%d %s\n",__LINE__,#expr);return 1;} } while(0)
static void unused(void *arg) { (void)arg; abort(); }

int main(void)
{
    unsigned cmds[PC_SCRIPT_PATHS]={0};
    for (unsigned seed=0;seed<65536;seed++) {
        gSharedState.frame=0x5abc0000|seed;
        CHECK(Script_InitShared(0) && !Script_GetFrame() && !func_02021c30(cmds));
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
    for (int i=0;i<PC_SCRIPT_PATHS;i++) CHECK(func_02022290(i)==&cmds[i]);
    CHECK(!Script_SetPath(-1,cmds) && !Script_SetPath(PC_SCRIPT_PATHS,cmds));
    PcScriptState *c=func_02021c30(cmds);
    CHECK(c && c->pc==cmds && !func_02021c30(cmds+1));
    c->timer=4; c->values[31]=11; c->stack[3]=cmds+5;
    CHECK(func_02021cbc(c) && !func_02021cbc(c));
    CHECK(func_02021c30(cmds+1)==c && c->pc==cmds+1 && !c->timer && !c->values[31] && !c->stack[3]);
    CHECK(func_02021bac() && !c->pc && func_02021bac());
    int matrix[12];
    for (int i=0;i<12;i++) matrix[i]=17-i*41;
    CHECK(func_02023214(matrix));
    matrix[0]=0;
    CHECK(pc_script_camera_matrix()[0]==17);
    for (int i=1;i<12;i++) CHECK(pc_script_camera_matrix()[i]==matrix[i]);
    CHECK(!func_02022608(0,NULL));
    for (int i=1;i<=255;i++) {
        int src[]={i,-i,i*11}, id=-1;
        CHECK(!func_020225b4(i,src,1) && func_02022540(i+500)==i);
        for (int n=0;n<=3;n++) {
            CHECK(func_020225b4(i,src,n));
            int *v=func_02022608(i,&id);
            CHECK(v && id==i+500);
            for (int j=0;j<3;j++) CHECK(v[j]==(j<n?src[j]:0));
        }
    }
    CHECK(func_02022540(999)==-1);
    for (int i=255;i>0;i-=2) CHECK(func_02022580(i) && !func_02022580(i));
    for (int i=1;i<=255;i+=2) CHECK(func_02022540(i)==i && func_02022608(i,NULL)[1]==-i);
    for (int type=0;type<=2;type++) for (int mode=0;mode<=4;mode++) {
        PcRequestTarget t={.a=5,.b=7,.mode=3,.flag=1};
        Request r={.type=type,.a=5,.b=7,.sub=&t,.callback=unused,.arg=cmds};
        Query q={.id=cmds,.mode=mode};
        CHECK(!func_02022b74(&r));
        r.name[0]='A';
        CHECK(func_02022b74(&r));
        r.name[0]='B';
        CHECK(func_02022b74(&r) && !duel_pending(1));
        const Request *e=duel_pending(0);
        CHECK(e && e->name[0]=='B' && e->arg==cmds && e->sub==&t);
        CHECK(func_02022d54(&q));
        CHECK((type?t.a:e->a)==(mode==0||mode==1?-1:5));
        CHECK((type?t.b:e->b)==(mode==0||mode==2?-1:7));
        CHECK((mode==0||mode==3)?(!e->callback&&!e->arg):(e->callback==unused&&e->arg==cmds));
        CHECK(func_02023188() && !duel_pending(0));
    }
    Request r={.name={'C'}};
    for (int i=0;i<143;i++) { r.a=i; CHECK(func_02022b74(&r)); }
    r.a=143;
    CHECK(!func_02022b74(&r));
    r.a=31; r.arg=cmds;
    CHECK(func_02022b74(&r) && duel_pending(31)->arg==cmds);
    CHECK(func_02023188() && !duel_pending(0));
    printf("script checks=%u\n",checks);
    return 0;
}
