#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "menu/menu.h"

typedef unsigned u32;
typedef unsigned short u16;
static struct { int state,busy; } gOv002_DuelScene;
static struct { int dialogResult; } gOv002_Duel;
static struct { int count; } gOv002_CardList;
_Alignas(8) static unsigned char host_io[0x2000];
static int seed,entries[8],ids[8];
typedef struct { int n,args[192],ranks[8],answer,state; } Trace;
static Trace t;
static int log_call(int op,int x){
    assert(t.n<191);
    t.args[t.n++]=op;t.args[t.n++]=x;
    return x;
}
#define Memory_FreeBlock(p) log_call(1,(p)==entries)
#define Ov002_MarkDuelBonusSeen(i) log_call(2,i)
#define Ov002_UpdateDialogButton(p) log_call(3,(p)->value)
#define Ov002_IsDialogVisible(p) log_call(4,seed&1)
#define Ov002_IsDialogBlocking(p) log_call(5,seed&2)
#define Ov002_GetSecondReplyValue() log_call(6,seed&4)
#define Ov002_GetRemainingRitualLevel() log_call(7,seed&4)
#define Ov002_DoesDialogCaptureInput(p) log_call(8,seed&8)
#define Touch_IsHeld() log_call(9,seed&16)
#define Touch_IsReleased() log_call(10,seed&32)
#define Ov002_UpdateDuelResults(p) log_call(11,(p)->total)
#define Ov002_DrawDialogChoice(p,i) log_call(12,i)
#define Ov002_GetListSelectionLimit() log_call(13,1+seed%4)
#define Ov002_GetCardListCount() log_call(14,8)
#define Ov002_GetListSelectionOrder(i) log_call(15,t.ranks[i])
#define Ov002_SetChosenListIndex(i) log_call(16,i)
void Ov002_OpenDialog(PcMenu *p,int m,uintptr_t v,unsigned bits){
    assert(m==32 && !v && bits==p->bits);log_call(17,m);
}
void Ov002_HandleDialogTouch(PcMenu *p){log_call(18,p->index);}
void Ov002_HandleDialogKeys(PcMenu *p){log_call(19,p->index);}
void Ov002_RequestDialogClose(void *p){((PcMenu *)p)->closing=1;log_call(20,gOv002_Duel.dialogResult);}
int Ov002_GetDisplayedListCardId(PcMenu *p,int i){return log_call(21,p->entries[i]);}
int Ov002_GetDisplayedListSelectionOrder(PcMenu *p,int i){return log_call(22,t.ranks[p->entries[i]]);}
static void Ov002_SetListSelectionOrder(int i,int rank){t.ranks[i]=rank;log_call(23,i*16+rank);}
/* BODIES */
static Trace run(PcMenu *p,int pc){
    memset(&t,0,sizeof t);
    for(int i=0;i<8;i++)t.ranks[i]=(seed+i)%4;
    gOv002_Duel.dialogResult=-1;
    gOv002_DuelScene.state=(seed>>6)%3;
    gOv002_DuelScene.busy=(seed>>7)%3-1;
    memset(host_io+0x1000,seed,80);
    if(pc)Ov002_UpdateDialog(p);else original(p);
    t.answer=gOv002_Duel.dialogResult;
    t.state=gOv002_DuelScene.state;
    return t;
}
int main(void){
    int n=0;
    gOv002_CardList.count=8;
    for(int i=0;i<8;i++)entries[i]=7-i;
    for(int mode=-80;mode<=32;mode++)for(seed=0;seed<512;seed++)
    for(int b=0;b<6;b++){
        PcMenu a={.active=seed!=0,.mode=mode,.count=8,.index=seed%8,.total=seed%3,
                  .invalid=1,.selection=1,.cursor=1,.entries=entries,.ids=ids,
                  .fade=seed%18,.closing=seed%5==0,.options=3,.bits=0x07310002};
        for(int i=0;i<8;i++)a.icons[i]=(1+i)|((i&1)<<15);
        for(int i=0;i<3;i++)a.buttons[i]=(PcMenuButton){.f0=i>=b%3,.state=b<3?16:15,.value=10+i};
        PcMenu c=a;
        Trace ref=run(&a,0);
        unsigned char image[80];memcpy(image,host_io+0x1000,80);
        Trace got=run(&c,1);
        assert(!memcmp(&a,&c,sizeof a) && !memcmp(&ref,&got,sizeof ref));
        assert(!memcmp(image,host_io+0x1000,80));n++;
    }
    printf("%d menu update pairs\n",n);
}
