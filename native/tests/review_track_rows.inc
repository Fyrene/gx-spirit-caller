#include <stdlib.h>
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_model.h"
#include "script_data.h"
#include "animation_loader.h"
#include "model_loader.h"
#include "resources.h"
static const PcCardInput rows[]={/* TABLE */};
static const int views[][3]={/* VIEWS */};
static const char gModelPathFormat[]="ARC:/%s";
static int pass,trace[2][8],used[2],runs;
static void play(int kind,int mode,unsigned value,int on){
    assert(!value && on && used[pass]<8);trace[pass][used[pass]++]=kind+mode;
}
#define Object3d_SetNodeAnimationMode(p,m,v,a) play(10,m,v,a)
#define Object3d_SetMatrixAnimationMode(p,m,v,a) play(20,m,v,a)
static void *lookup(void *block,const char *name,int texture){
    size_t n;void *p=duel_arc_member(block,duel_block_length(block),name,&n);
    assert(p && n>=32 && !memcmp(p,texture?"YITA":"YICA",4));
    static unsigned char snapshot[2][56];
    size_t size=texture?28:56;
    assert(n>=size);
    return memcpy(snapshot[texture],p,size);
}
#define Object3d_LoadFile(s) duel_try_load(s,4,0)
#define Object3d_FreeNodeAnimation(p) ((void)(p))
#define Object3d_FreeMatrixTracks(p) ((void)(p))
#define Memory_Free(p) duel_free(p)
/* EUR */
#undef Memory_Free
#undef Object3d_FreeNodeAnimation
#undef Object3d_FreeMatrixTracks
static PcCardObject *related(int i){(void)i;abort();}
#define Script_LoadModelAnimation tested_swap
/* PC */
static PcCardObject r,p;
static PcCardInput decoded[629];
static void step(int idx,unsigned flags,int row){
    assert(row>=0 && row<629);
    used[0]=used[1]=0;
    pass=0;assert(reference(&r,idx,flags,rows+row));
    pass=1;int ok=Script_LoadModelAnimation(&p,idx,flags,decoded+row);
    if(!ok)fprintf(stderr,"row %d slot %d flags %x model %s\n",row,idx,flags,p.input.file);
    assert(ok && r.animation==p.animation && used[0]==used[1]);
    assert(!memcmp(trace[0],trace[1],used[0]*sizeof(int)));
    for(int i=0;i<3;i++)assert(!!r.resources[i]==!!p.resources[i]);
    assert(!!r.target->f80==!!p.target->f80 && !!r.target->animdata==!!p.target->animdata);
    if(p.target->f80){
        PoseData *pose=p.target->f80;
        assert(duel_block_length(p.target->pose_archive));
        assert(!memcmp(r.target->f80,"YICA",4));
        int tracks;memcpy(&tracks,(char *)r.target->f80+52,4);
        assert(tracks==pose->track_count);
    }
    if(p.target->animdata){
        assert(duel_block_length(p.target->texture_archive));
        unsigned n;memcpy(&n,(char *)r.target->animdata+24,4);
        assert(n==p.target->animdata->count);
    }
    runs++;
}
int main(int argc,char **argv){
    assert(argc==3 && card_open_eur(argv[1]));
    assert(duel_script_data_load(argv[2]));
    for(int i=0;i<629;i++){
        PcCardInput input;
        int table=i<614?PC_PLANES:i<628?PC_GUARD:PC_FLOAT;
        assert(pc_decode_card_track(pc_table_operand(table),i<614?i:i<628?i-614:0,&input));
        decoded[i]=input;
        assert(!strcmp(rows[i].file,input.file) && !strcmp(rows[i].model,input.model));
        for(int k=0;k<=2;k+=2){
            assert(!!rows[i].animations[k]==!!input.animations[k]);
            if(input.animations[k])assert(!strcmp(rows[i].animations[k],input.animations[k]));
        }
    }
    int initial=duel_live_bytes(0),floats=0;
    for(int j=0;j<614;j++){
        int model=views[j][0],guard=views[j][1],bits=views[j][2];
        assert(guard>=0 && guard<14);
        Context a={0},b={0};
        r=(PcCardObject){.target=&a};
        p=(PcCardObject){.target=&b,.input=rows[model]};
        r.resources[0]=duel_try_load(p.input.file,4,0);
        p.resources[0]=duel_try_load(p.input.file,4,0);
        size_t bytes;
        void *file=archive_member(p.resources[0],p.input.model,&bytes);
        assert(file && bytes>=56);
        int nodes;memcpy(&nodes,(char *)file+48,4);
        b.model.f08=duel_try_allocate(nodes*sizeof(ModelNode),4,0);
        assert(b.model.f08);
        step(-1,5,model);
        if(bits&4){assert(nodes==1);step(1,129,628);floats++;}
        if(!(bits&1)){
            step(0,5,614+guard);
            assert(!(bits&16));
            step(-1,5,model);
            step(0,4,614+guard);
        }
        if(bits&8){assert(nodes==1);step(1,129,628);floats++;}
        step(-1,1,46);
        assert(!b.f80);
        if(bits&12){step(1,129,628);assert(b.f80);}
        step(-1,1,47);
        step(-1,5,model);
        step(-1,5,model);
        if(b.f80)detach_track(&b,0);
        if(b.animdata)detach_track(&b,1);
        if(b.animentries)Object3d_FreeMatrixStates(b.animentries);
        duel_free(b.model.f08);
        for(int i=0;i<3;i++)if(p.resources[i]){
            duel_free(p.resources[i]);duel_free(r.resources[i]);
        }
        assert(duel_live_bytes(0)==initial);
    }
    printf("614 models, %d track pairs, %d initial float requests\n",runs,floats);
}
