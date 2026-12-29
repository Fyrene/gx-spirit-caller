#undef NDEBUG
#include <assert.h>
typedef struct { void *p; unsigned char flags; } MainObj;
typedef struct { void *w80,*w88; } Sub;
typedef struct { void *w0,*arr[3]; Sub *w10; short h14; unsigned char b0; } P;
typedef struct { P p; } Obj;
typedef struct { unsigned count, args[40]; } Trace;
static Trace trace;
static Context target;
static PcCardObject parent;
static char token[8];
static void log_op(int id,void *owner,unsigned op,unsigned value,int flag){
    assert(owner==&target && trace.count<=36);
    unsigned args[]={id,op,value,flag};
    memcpy(trace.args+trace.count,args,sizeof args);
    trace.count+=4;
}
#define Object3d_SetNodeAnimationMode(...) log_op(1,__VA_ARGS__)
#define Object3d_SetColourAnimationMode(...) log_op(2,__VA_ARGS__)
#define Object3d_SetMatrixAnimationMode(...) log_op(4,__VA_ARGS__)
#define Object3d_SetTextureFrameMode(...) log_op(8,__VA_ARGS__)
#define Object3d_SetVisibilityFrameMode(...) log_op(16,__VA_ARGS__)
static PcCardObject *related(int i){assert(i==7);log_op(0,&target,i,0,0);return &parent;}
static int refs;
static void release(void *v){
    if(refs){assert(v==token+1);refs--;return;}
    log_op(3,&target,(char *)v-token,0,0);
}
#define Object3d_FreeNodeAnimation(v) log_op(1,&target,(char *)(v)-token,0,0)
#define Object3d_FreeMatrixTracks(v) log_op(2,&target,(char *)(v)-token,0,0)
#define Memory_Free(v) release(v)
#define Memory_FreeBlock(v) release(v)
/* SOURCES */
int main(void){
    int values[]={0,1,-1,32767,65535,-2147483647-1,2147483647};
    int n=0;
    PcCardObject o={.target=&target};
    for(int mask=0;mask<=255;mask++)
    for(int mode=0;mode<=65535;mode++){
        unsigned limit=mode<=2?28:1;
        for(unsigned j=0;j<limit;j++){
            unsigned flags=j<7?0:j<14?1:j<21?65534:65535;
            int value=values[j%7];
            MainObj a={&target,mask};
            o.animation=mask;
            trace=(Trace){0};
            assert(eur_dispatch(&a,mode,flags,value)==1);
            Trace expected=trace;
            trace=(Trace){0};
            Script_SetAnimationModes(&o,mode,flags,value);
            assert(!memcmp(&expected,&trace,sizeof trace));
            n++;
        }
    }
    printf("%d dispatch pairs\n",n);
    n=0;
    for(int idx=-1;idx<=1;idx++)
    for(int flags=0;flags<=255;flags++)
    for(int borrowed=0;borrowed<2;borrowed++)
    for(int state=0;state<8;state++){
        void *slot=state&1?token+1:NULL;
        Sub sub={state&2?token+2:NULL,state&4?token+3:NULL};
        Obj old={.p={.w10=&sub,.h14=7,.b0=borrowed}};
        if(idx<0)old.p.w0=slot;
        else old.p.arr[idx]=slot;
        target=(Context){.f80=sub.w80,.animdata=sub.w88,
            .pose_archive=sub.w80?slot:NULL,.texture_archive=sub.w88?slot:NULL};
        o=(PcCardObject){.target=&target,.index=7,.borrowed=borrowed};
        parent=(PcCardObject){0};
        o.resources[idx+1]=parent.resources[idx+1]=slot;
        trace=(Trace){0};
        assert(eur_drop(&old,idx,flags)==1);
        Trace expected=trace;
        trace=(Trace){0};
        refs=slot?(!!(flags&1)&&!!target.f80)+(!!(flags&4)&&!!target.animdata):0;
        assert(Script_UnloadModelAnimation(&o,idx,flags)==1 && !refs);
        assert(!memcmp(&trace,&expected,sizeof trace));
        assert(sub.w80==target.f80 && sub.w88==target.animdata);
        assert(target.pose_archive==(sub.w80?slot:NULL));
        assert(target.texture_archive==(sub.w88?slot:NULL));
        assert(parent.resources[idx+1]==slot);
        assert(o.resources[idx+1]==(idx<0?old.p.w0:old.p.arr[idx]));
        n++;
    }
    printf("%d release pairs\n",n);
}
