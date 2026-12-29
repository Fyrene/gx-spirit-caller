#undef NDEBUG
#include <assert.h>
#include "card.h"
#include "script_providers.h"
#include "object_update.h"
#include "texture_queue.h"
#include "resources.h"
#include "script_command.h"
extern int Script_InitShared(int);
extern int Script_GetSharedValue(int);
/* Run the real interpreter through the next common-command boundary.
 * Keep actual pack addresses and all operand and archive loaders. */
static const unsigned *first;
static int stop_after_one(PcScriptState *s,const PcScriptPools *p){
    assert(p==&pc_script_pools);
    return s->pc!=first;
}
#define pc_update_card single
#define pc_run_command stop_after_one
#include "card_update.c"
#undef pc_run_command
#undef pc_update_card
static const unsigned sites[][3]={/* TRACKS */};
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    assert(Script_InitShared(1) && Script_InitModelPool(112));
    Context objects[2]={0};
    gObject3dState.objects=objects;
    gObject3dState.count=2;
    assert(TextureVram_Init(3,16,0x18000,0,0x3000));
    unsigned n;
    const PcScriptPart *parts=duel_script_parts(101,&n);
    assert(n>4 && parts[4].kind==3);
    const unsigned *p=parts[4].commands;
    assert(p[0]==0x69000000 && p[3]==0x42000005 && p[5]==0xf0000000);
    PcCardObject *o=Script_CreateModel(p);
    assert(o && Script_UpdateModel(o) && o->state.pc==p+5 && o->state.timer==1);
    assert(gScriptModelPool.ranges[0].count==56 && gScriptModelPool.ranges[2].count==8);
    assert(o->target && o->resources[0] && !Script_GetSharedValue(28));
    assert(Script_UpdateModel(o) && o->state.pc==p+5 && o->state.timer==2);
    while(o->target->active)assert(TextureVram_ProcessUpload());
    assert(Script_ReleaseModel(o));
    for(int j=0;j<3;j++) Object3d_Update();
    int initial=duel_live_bytes(0);
    unsigned swaps=0;
    for(unsigned i=0;i<sizeof sites/sizeof *sites;i++){
        parts=duel_script_parts(sites[i][0],&n);
        assert(n>sites[i][1] && parts[sites[i][1]].kind==3);
        first=(const unsigned *)parts[sites[i][1]].commands+sites[i][2];
        assert(first[0]>>24==0x60);
        o=Script_CreateModel(first);
        PcCardInput plane;
        assert(o && pc_decode_card_input(pc_table_operand(PC_PLANES),/* PLANE */,&plane));
        assert(Script_LoadModel(o,&plane,-1,-1));
        while(o->target->active) assert(TextureVram_ProcessUpload());
        int slot=(signed char)(first[1]>>24);
        unsigned flags=(first[1]>>16)&255;
        int idx=(first[0]>>16)&255 ? (slot<0?/* PLANE */:/* GUARD */) : (int)(first[1]&65535);
        if((first[0]>>16)&255)o->state.values[(first[1]&65535)-32]=idx;
        PcCardInput expected;
        assert(pc_decode_card_track(first+2,idx,&expected));
        o->state.timer=23;
        assert(single(o,&pc_script_pools) && o->state.pc==first+3 && o->state.timer==1);
        assert(o->resources[1+slot] && duel_block_length(o->resources[1+slot]));
        if(flags&1)assert(!!o->target->f80==!!expected.animations[0]);
        if(flags&4)assert(!!o->target->animdata==!!expected.animations[2]);
        assert(Script_ReleaseModel(o));
        for(int j=0;j<3;j++) Object3d_Update();
        assert(duel_live_bytes(0)==initial);
        swaps++;
    }
    assert(swaps==18);
    printf("linked 69/42/f0 and %u track commands with release\n",swaps);
}
