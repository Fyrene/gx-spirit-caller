#undef NDEBUG
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script_sprite.h"
#include "script_command.h"
#include "script_providers.h"
#include "resources.h"
#include "display_regs.h"
#include "card_storage.h"
#include "card.h"
#include <nitro/mi.h>
#include <nitro/types.h>
extern int Script_InitShared(int),Script_SetPath(int,void *);
extern int ScriptObject_ReadOperand(void *,int,int);
extern void *Script_GetSharedHandle(int);
static int ScriptObject_RunCommand(PcScriptSprite *o){
    return pc_run_command(&o->state,&pc_script_pools);
}
static const char *paths[]={"trunk/cursor.LZ5bg","trunk/cursor2.LZ5bg",
    "Getpack/rare.LZncgr","Getpack/rare.LZnclr","Getpack/rare.LZncer","Getpack/rare.LZnanr"};
typedef struct {unsigned path,mode,x,y;int pos[3];unsigned flags;} Arg;
typedef struct {unsigned names[4],kind,x,y;int pos[3];unsigned flags;} Input;
static Arg images[]={{0,512,128,0,{16,32,48},0},{1,512,256,32,{-16,0,48},0}};
static Input sets[]={{{2,3,4,5},1024,128,0,{-16,32,48},0}};
static const unsigned *lookup(const unsigned *p,int i,int animated){
    assert(*p==7 && i>=0 && i<=(animated?0:1));
    return animated?(unsigned *)&sets[i]:(unsigned *)&images[i];
}
static const char *path_at(const unsigned *p){assert(*p<6);return paths[*p];}
static const char *indexed_path(const unsigned *p,int i){assert(*p==8 && i>=0 && i<=1);return paths[i];}
static void image_load(PcScriptSprite *o,const Arg *r){
    PcObjInput in={.name=paths[r->path],.mode=r->mode&255,.size=r->mode>>8,.tile=r->x,.palette=r->y,
        .position={.x=r->pos[0],.y=r->pos[1],.z=r->pos[2]},.flags=r->flags};
    Script_ResetSprite(o,&in);
}
static void set_load(PcScriptSprite *o,const Input *r,int id){
    PcObjSet in={.picture=paths[r->names[0]],.colors=paths[r->names[1]],.cells=paths[r->names[2]],
        .animations=paths[r->names[3]],.mode=r->kind&255,.count=r->kind>>8,.tile=r->x,.palette=r->y,
        .position={.x=r->pos[0],.y=r->pos[1],.z=r->pos[2]},.flags=r->flags};
    Script_LoadAnimatedSprite(o,&in,id);
}
/* SOURCE */
extern unsigned char host_obj_tiles[2][0x40000];
typedef struct {
    PcScriptSprite obj;
    unsigned char io[8192],pal[2048],owner[512];
    int bytes,n,called,advance;
    char path[32];
    unsigned frames[4];
} View;
static View expected[40];
static unsigned char tiles[2][0x40000];
static int pairs;
static void check(PcScriptSprite *o,unsigned *cmd,int id,int pc){
    o->state.pc=cmd;
    assert((pc?native_step(o):eur(o))==1);
    View v={0};
    v.obj=*o;
    #define PAD(t,f,k) do {size_t a=offsetof(t,k)+1,b=offsetof(t,flags)+4; memset((u8 *)&v.obj.f+a,0,offsetof(t,tile)-a);memset((u8 *)&v.obj.f+b,0,sizeof(t)-b);} while(0)
    PAD(PcObjInput,image,size);PAD(PcObjSet,set,count);
    #undef PAD
    size_t a=offsetof(PcScriptSprite,frame)+sizeof o->frame;
    memset((u8 *)&v.obj+a,0,offsetof(PcScriptSprite,target)-a);
    a=offsetof(PcScriptSprite,target)+sizeof o->target;
    memset((u8 *)&v.obj+a,0,offsetof(PcScriptSprite,animations)-a);
    memcpy(v.io,host_io,sizeof v.io);memcpy(v.pal,host_palette,sizeof v.pal);
    v.bytes=duel_live_bytes(0);
    if(o->palette){
        size_t n=duel_block_length(o->palette);
        assert(n<=sizeof v.owner);memcpy(v.owner,o->palette,n);
        v.obj.palette=(u16 *)v.owner;
    }
    const Request *q=duel_pending(0);
    if(q){
        assert(!duel_pending(1) && q->sub==&o->target);
        v.n=q->type;v.called=q->callback!=NULL;
        strcpy(v.path,(const char *)q->name);
        if(q->callback)assert(q->arg==o);
    }
    v.obj.state.pc=NULL;
    v.advance=(int)(o->state.pc-cmd);
    for(int j=0;j<4;j++)if(o->active && o->animations[j]){
        v.frames[j]=pc_sprite_frame(o->animations[j]);
        v.obj.animations[j]=NULL;
    }
    v.obj.files[0]=v.obj.files[1]=NULL;
    if(v.obj.palette)v.obj.palette=(u16 *)expected[id].owner;
    if(!pc){expected[id]=v;return;}
    View *e=expected+id;
    assert(!memcmp(v.io,e->io,sizeof v.io) && !memcmp(v.pal,e->pal,sizeof v.pal));
    assert(!memcmp(v.owner,e->owner,sizeof v.owner) && v.bytes==e->bytes);
    assert(v.advance==e->advance && v.called==e->called && v.n==e->n && !strcmp(v.path,e->path));
    assert(!memcmp(v.frames,e->frames,sizeof v.frames));
    assert(!memcmp(&v.obj,&e->obj,sizeof v.obj));
    pairs++;
}
static void scene(int pc,int side,int op,int mode){
    assert(Script_InitShared(1) && Script_SetPath(1,(void *)paths[1]));
    memset(host_io,0,8192);memset(host_palette,0x55,2048);memset(host_obj_tiles,0xa5,sizeof tiles);
    int before=duel_live_bytes(0);
    PcScriptSprite obj[2]={0};
    PcScriptSprite *o=obj+(op==132);
    PcScriptSlot *slot=Script_GetCurrent();
    *slot=(PcScriptSlot){.count=2};
    for(int i=0;i<2;i++)slot->entries[i]=(PcScriptEntry){.type=5,.ptr=obj+i};
    if(op==132){obj[0].screen=side;set_load(obj,sets,-1);}
    unsigned load[]={((unsigned)op<<24)|(mode?0x10020u:0),7,0xf0000000,0xf0000000,0xf0000000};
    if(op==129 || op==131){load[2]=0x80000000;load[3]=32;}
    if(op==132)load[2]=0;
    int i=0;
    #define STEP(...) check(o,(unsigned[]){__VA_ARGS__,0xf0000000},i++,pc)
    STEP(0x87000000u+side);
    check(o,load,i++,pc);
    STEP(0x85000000,0x80000000,32);
    STEP(0x88000001,0x89000000,0xfffe0003,0,0x8b000000,0x00040002);
    o->state.values[3]=-3;o->state.values[4]=256;
    STEP(0x89010000,0x00240023,0);
    assert(o->position.x==-48 && o->position.y==4096);
    STEP(0x8c000001,0x8d000001,0x90000003);
    if(op<130){
        assert(o->busy);
        STEP(0x4e000000,1);
        STEP(0x4e010000,8);
        STEP(0x4e020001);
        o->state.values[2]=1;
        STEP(0x4e120022);
        STEP(0x4e110022,8);
        o->state.values[3]=16;o->state.values[4]=6;
        STEP(0x6d110000,0x00240023);
        assert(o->busy && o->animate && o->value==16 && o->duration==6);
        STEP(0x6d000000,0);
        assert(o->target.b==-1 && o->busy);
        STEP(0x6d000000,0x00060001);
        STEP(0x6e000000);
        STEP(0x6c000000,4,4,0x00020001,3);
        const Request *q=duel_pending(0);assert(q && q->callback);q->callback(q->arg);
    }else{
        STEP(0x8e000000,1,0xffff);
        STEP(0x8f00ffff,1);
    }
    STEP(0x6e000000,0x6b000000,0,0,0);
    STEP(0x6c000000,4,4,0x00020001,3);
    STEP(0x6d000000,0x00060001);
    STEP(0x6d000000,0);
    STEP(0x6d000000,0xffff0000);
    STEP(0x8a000000,0x0003ffff,4);
    if(op<130){STEP(0x4e020001);assert(o->busy);}
    STEP(0x86000000);
    #undef STEP
    if(op==132)Script_UnloadAnimatedSprite(obj);
    *slot=(PcScriptSlot){0};
    assert(duel_live_bytes(0)==before);
    if(pc)assert(!memcmp(tiles,host_obj_tiles,sizeof tiles));else memcpy(tiles,host_obj_tiles,sizeof tiles);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    for(int side=0;side<2;side++)for(int op=128;op<=132;op++)for(int mode=0;mode<2;mode++)
        for(int pc=0;pc<2;pc++)scene(pc,side,op,mode);
    printf("sprite steps %d\n",pairs);
}
