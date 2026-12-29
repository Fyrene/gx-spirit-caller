#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card_model.h"
typedef unsigned u32;
typedef PcCardInput Config;
typedef struct {int unused;} PoseData;
static int heap_ok,shared,releases,old_handle,archive_token;
static PcCardObject peer;
static PcCardInput inputs[1]={{.file="archive",.model="model",.animations={"pose"},.position={.x=32,.y=-80}}};
static PcCardObject *related(int i){assert(i==3);return &peer;}
static void Memory_Free(void *p){assert(p==&old_handle);releases++;}
static void Memory_FreeBlock(void *p){Memory_Free(p);}
static int Object3d_CheckFileFits(const char *s){assert(s==inputs->file);return heap_ok;}
static void *Object3d_LoadFile(const char *s){assert(s==inputs->file);return &archive_token;}
static void *duel_try_load(const char *s,int a,int b){assert(a==4 && !b);return heap_ok?Object3d_LoadFile(s):NULL;}
static int mount(void *p){assert(p==&archive_token);return 0;}
static void *archive_member(void *p,const char *s,size_t *n){
    assert(s && n && !mount(p));return NULL;
}
static PoseData *open_pose(void *p,size_t n){(void)p;(void)n;abort();}
static int Script_SetSharedValue(unsigned i,unsigned v){assert(i==28);shared=v;return 1;}
static int ScriptObject_ReadOperand(void *o,int m,int v){assert(o && !m && !v);return v;}
static int pc_decode_card_input_impl(const unsigned *p,int n,PcCardInput *out){
    assert(*p==1 && !n);*out=inputs[n];return 1;
}
#define pc_decode_card_input pc_decode_card_input_impl
#define pc_decode_card_track pc_decode_card_input_impl
#define EVAL(w) ScriptObject_ReadOperand(o,((w)>>16)&255,(unsigned short)(w))
#define read_arg(s,m,v) ScriptObject_ReadOperand(s,m,(unsigned short)(v))
/* SOURCE */
static int original(PcCardObject *o){
    unsigned word=*o->state.pc;
    switch(word>>24){
    /* EUR */
    }
    return 1;
}
static int native(PcCardObject *o){
    PcScriptState *s=&o->state;
    unsigned *p=s->pc,word=*p,mode=(word>>16)&255;
    int n;
    switch(word>>24){
    case 0x42:return pc_load_card_command(o);
    case 0x60: /* TRACK */
    }
    return 1;
}
int main(void){
    int matches=0,stops=0,release_diff=0;
    for(int seed=0;seed<256;seed++)for(int borrow=0;borrow<=1;borrow++){
        unsigned words[]={0x42000000,1,1};
        PcCardObject before={.state={.pc=words,.timer=seed},.parameters={seed,-seed}};
        for(int i=0;i<3;i++)peer.resources[i]=&archive_token;
        heap_ok=seed&1;shared=-1;
        PcCardObject a=before,b=before;
        assert(!eur_model(&a,inputs,borrow?3:-1,-1));
        int expected=shared;
        shared=-1;
        assert(!Script_LoadModel(&b,inputs,borrow?3:-1,-1));
        assert(shared==expected && shared==(borrow?-1:!heap_ok));
        assert(!memcmp(&a,&b,sizeof a));matches++;
        if(!borrow){
            a=b=before;
            assert(original(&a)==1);
            int ret=native(&b);
            assert(ret==(heap_ok?-1:1) && a.state.pc==words+2);
            if(heap_ok){assert(b.state.pc==words);stops++;}
            else assert(!memcmp(&a,&b,sizeof a));
        }
        heap_ok=1;
        Context target={0};
        before.target=&target;before.index=3;before.borrowed=borrow;
        for(int idx=0;idx<=1;idx++){
            words[0]=0x60000000;words[1]=((unsigned)idx<<24)|0x10000;
            before.resources[1+idx]=(seed&2)?&old_handle:NULL;
            a=b=before;
            releases=0;
            assert(original(&a)==1 && a.state.pc==words+3);
            int freed=releases;
            releases=0;
            assert(native(&b)==1 && b.state.pc==words+3);
            assert(!memcmp(&a,&b,sizeof a));
            assert(freed==!!(seed&2) && releases==(!borrow && freed));
            release_diff+=freed!=releases;
            assert(a.resources[1+idx]==&archive_token && b.resources[1+idx]==&archive_token);
            matches++;
        }
    }
    assert(matches==1536 && stops==128 && release_diff==256);
    printf("model %d paired failures, %d continuation differences, %d release differences\n",
           matches,stops,release_diff);
}
