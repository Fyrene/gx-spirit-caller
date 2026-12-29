#include <stdlib.h>
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "resources.h"
#include "model_loader.h"
#include "card_model.h"
#include "model_instance.h"
#include "script_data.h"
static void *archive;
static const char gModelPathFormat[]="ARC:/%s";
static struct {int flags,reserved;} state3d;
#include "object_update.h"
#include "texture_queue.h"
extern int Script_InitShared(int),Script_GetSharedValue(int);
#define gObject3dState state3d
static PcCardObject *owner;
static PcCardObject *related(int i){assert(!i);return owner;}
static int shared;
static int Object3d_CheckFileFits(const char *s){archive=duel_try_load(s,4,0);return archive!=NULL;}
static void *Object3d_LoadFile(const char *s){assert(s);return archive;}
static int mount(void *p){return p && p==archive;}
static void *Archive_GetFileAddress(const char *s){
    size_t n;return duel_arc_member(archive,duel_block_length(archive),s,&n);
}
static void require_member(const char *s){
    char path[32];assert((unsigned)snprintf(path,sizeof path,"ARC:/%s",s)<32);
    assert(Archive_GetFileAddress(path));
}
#define Script_SetSharedValue(i,v) (shared=(v))
/* SOURCE */
#undef gObject3dState
/* CHILD */
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    assert(Script_InitShared(1) && Script_InitModelPool(112));
    Context objects[2]={0};
    gObject3dState.objects=objects;
    gObject3dState.count=2;
    assert(TextureVram_Init(3,16,0x18000,0,0x3000));
    unsigned n;
    const PcScriptPart *initial=duel_script_parts(0,&n);
    const PcScriptPart *effects=duel_script_parts(4,&n);
    const PcScriptPart *focus=duel_script_parts(PC_FOCUS_SCRIPT,&n);
    const unsigned *tables[]={(const unsigned *)focus[0].commands+1,
        (const unsigned *)initial[55].commands+6,(const unsigned *)effects[0].commands+2};
    const int sizes[]={10,115,174,29,18,56,614,14,1,2,4,2,7,7,9,1,7,1};
    int loaded=0,missing=0,children=0;
    for(int t=0;t<18;t++)for(int i=0;i<sizes[t];i++){
        if(t==2 && i==21)continue;
        PcCardInput input;
        if(!pc_decode_card_input(t<3?tables[t]:pc_table_operand(t-3),i,&input)){
            assert(t==7 || t==8 || t==9 || t==10 || t==13 || t==15 || t==16);
            continue;
        }
        PcCardObject *o=Script_CreateModel(effects[0].commands);assert(o);
        PcCardObject a=*o;
        shared=-1;
        int expected=eur_model(&a,&input,-1,-1);
        int ok=Script_LoadModel(o,&input,-1,-1);
        assert(expected==ok && shared==Script_GetSharedValue(28));
        assert(a.flags==o->flags && a.animation==o->animation && o->state.pc==a.state.pc);
        assert(!memcmp(&a.position,&o->position,sizeof a.position));
        assert(!memcmp(&a.scale,&o->scale,sizeof a.scale));
        assert(!memcmp(a.axes,o->axes,sizeof a.axes));
        if(ok){
            assert(o->target && o->target->self==o->target);
            assert(state3d.flags==(int)gObject3dState.flags && state3d.reserved==(int)gObject3dState.reserved);
            while(o->target->active)assert(TextureVram_ProcessUpload());
            int borrow=(t==0 && i==8) || (t==2 && (i==2 || i==17 || i==18 || i==19 || i==46 || i==64)) || t==17;
            if(borrow){
                owner=o;
                int parent=t==2 && (i==2 || i==46 || i==64)?-1:0;
                PcCardObject *child=Script_CreateModel(effects[0].commands);
                assert(child);
                PcCardObject other=*child;
                archive=o->resources[0];
                shared=-1;
                assert(eur_model(&other,&input,0,parent));
                assert(make_child(child,&input,0,parent) && shared==-1);
                assert(child->borrowed && child->resources[0]==archive);
                assert(child->flags==other.flags && child->animation==other.animation);
                assert(child->target && child->target->self==child->target && child->target->parent==(parent<0?NULL:o->target));
                while(child->target->active)assert(TextureVram_ProcessUpload());
                assert(Script_ReleaseModel(child));
                for(int j=0;j<3;j++)Object3d_Update();
                assert(duel_block_length(archive));
                children++;
            }
            duel_free(a.resources[0]);loaded++;
        }else{assert(t==1 && i>=112 && !o->target);missing++;}
        assert(Script_ReleaseModel(o));
        for(int j=0;j<3;j++)Object3d_Update();
        assert(!objects[0].on && !objects[1].on);
    }
    printf("%d models, %d missing archive pairs\n",loaded,missing);
    assert(children==8 && loaded==1031 && missing==3);
}
