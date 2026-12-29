#include "game/ov021_core.h"
#include <stdlib.h>
#include <string.h>
#include "../../src/overlay021/Ov021_GetRandom.c"
#include "../../src/overlay021/Ov021_PickCards.c"
#include "../../src/overlay021/Ov021_ShuffleCards.c"
#define CHECK(x) do { if (!(x)) abort(); } while (0)
int eur_draw(PairGame *);
const char gOv021_CardPathFormat[]="/card128/%04d.5tx";
u32 gStaffRollPairGameScript[1];
static PcScriptSlot slot;
static int objects[21], logwords[512], used;
static PairGame game;
static void record(int op,int key,int value){
    CHECK(used<=509);
    logwords[used++]=op;
    logwords[used++]=key;
    logwords[used++]=value;
}
unsigned *duel_script_header(unsigned index){
    CHECK(index==PC_CREDIT_PAIRS);
    return gStaffRollPairGameScript;
}
void *Script_Open(unsigned *script){
    CHECK(script==gStaffRollPairGameScript);
    record(-1,0,0);
    return &slot;
}
int Script_Start(PcScriptSlot *p){
    CHECK(p==&slot);
    record(-2,0,0);
    return 1;
}
void *Script_FindObject(void *p,int kind,int index){
    CHECK(p==&slot && kind==OBJECT_3D && index>=0 && index<21);
    record(-3,kind,index);
    return objects+index;
}
void ScriptObject_SetValue(void *p,int key,int value){
    record((int *)p-objects,key,value);
}
int Script_SetPath(int index,void *path){
    CHECK(index>=0 && index<=5 && path==game.paths[index]);
    record(-4,index,game.paths[index][0]);
    return 1;
}
int Ov021_ShowPairGame(PairGame *p,int show){
    CHECK(p==&game && p->delay==60);
    record(-5,show,0);
    return 1;
}
int Ov021_InitPairGameLayer(PairGame *p){
    CHECK(p==&game);
    record(-6,0,0);
    return 1;
}
int main(void){
    int cards[1100], trace[512], words=0, count=0;
    PairGame before, expected;
    for(int i=0;i<1100;i++) cards[i]=4001+i;
    for(int cursor=0;cursor<10;cursor++) for(int reuse=0;reuse<2;reuse++)
    for(int size=5;size<=1100;size+=1095) for(int seed=0;seed<65536;seed+=257){
        memset(&before,0,sizeof before);
        before.cardList=cards;
        before.cardListCount=size;
        before.script=reuse?&slot:NULL;
        before.column=cursor%5;
        before.row=cursor/5;
        before.seed=seed;
        before.chosenCount=2;
        before.pairsFound=5;
        memset(before.paths,'?',sizeof before.paths);
        for(int i=0;i<10;i++) before.faceUp[i]=1;
        for(int pass=0;pass<2;pass++){
            memcpy(&game,&before,sizeof game);
            used=0;
            CHECK((pass?Ov021_DealCards:eur_draw)(&game)==1);
            if(!pass){
                memcpy(&expected,&game,sizeof game);
                words=used;
                memcpy(trace,logwords,used*sizeof(int));
            }
        }
        CHECK(words==used && !memcmp(trace,logwords,used*sizeof(int)));
        CHECK(!memcmp(&expected,&game,sizeof game));
        count++;
    }
    printf("credits draws %d\n",count);
}
