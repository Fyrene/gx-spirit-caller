#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card_model.h"
#include "model_loader.h"
/* Valid container, one directory entry "model". Decoder is an observer. */
static unsigned archive[]={
    0x4352414e,0x0100fffe,72,0x00030010,
    0x46415442,20,1,0,4,
    0x464e5442,24,8,0x10000,0x646f6d05,0x6c65,
    0x46494d47,12,0x1234
};
static int shared,called;
static struct {int flags,reserved;} state3d;
#define gObject3dState state3d
static const char gModelPathFormat[]="ARC:/%s";
static PcCardObject peer;
static PcCardObject *related(int i){assert(i==3);return &peer;}
static int Object3d_CheckFileFits(const char *s){return s!=NULL;}
static void *Object3d_LoadFile(const char *s){assert(s);return archive;}
static void *duel_try_load(const char *s,int a,int b){assert(a==4 && !b);return Object3d_LoadFile(s);}
static size_t duel_block_length(void *p){assert(p==archive);return sizeof archive;}
static int mount(void *p){return p==archive;}
static void *Archive_GetFileAddress(const char *s){
    if(!strcmp(s,"ARC:/model"))return archive+17;
    assert(!strcmp(s,"ARC:/missing"));return NULL;
}
static int Script_SetSharedValue(unsigned i,unsigned v){assert(i==28);shared=v;return 1;}
static int decode(void *data){called=data?1:-1;return 2;}
/* SOURCE */
int main(void){
    int counts[3]={0};
    peer.resources[0]=archive;
    for(int seed=1;seed<=256;seed++)for(int borrow=0;borrow<=1;borrow++)for(int k=-2;k<5;k++){
        PcCardInput input={.file="archive",.model=k==-2?"missing":"model"};
        if(k>=0)input.animations[k]="absent";
        PcCardObject a={.parameters={seed,-seed},.animation=31,.state={.timer=seed}},b=a;
        int idx=borrow?3:-1;
        shared=-1;called=0;state3d.flags=state3d.reserved=0;
        assert(eur_model(&a,&input,idx,-1)==2);
        assert(called==(k==-2?-1:1) && state3d.flags==seed && state3d.reserved==-seed);
        int expected=shared;
        shared=-1;called=0;state3d.flags=state3d.reserved=0;
        int ret=Script_LoadModel(&b,&input,idx,-1);
        assert(!memcmp(&a,&b,sizeof a) && shared==expected && shared==(borrow?-1:0));
        assert(a.resources[3]==(k==-2?NULL:archive+17));
        if(k==-2){
            assert(!ret && !called && !state3d.flags && !state3d.reserved);counts[0]++;
        }else{
            assert(state3d.flags==seed && state3d.reserved==-seed);
            if(k==-1){assert(called==1 && ret==2);counts[1]++;}
            else{assert(!ret && !called);counts[2]++;}
        }
    }
    printf("missing models %d, controls %d, animation preflight differences %d\n",counts[0],counts[1],counts[2]);
}
