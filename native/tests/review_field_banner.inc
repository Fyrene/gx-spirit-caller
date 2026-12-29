#undef NDEBUG
#include <assert.h>
extern const short gSinCosTable[];
static int snd,opened;
static char path[96];
static int calls[16],n;
_Alignas(4) static unsigned char gOv002_DuelScene[256];
#define Sound_PlayEffect test_sound
static int Sound_PlayEffect(int id,int a,int b,int c){
    assert(a==-1 && !b && c==1);snd=id;return 1;
}
static void *duel_file_load(const char *s,int a,int b){
    assert(a==4 && !b && strlen(s)<sizeof path);strcpy(path,s);return path;
}
static void duel_free(void *file){assert(file==path);calls[n++]=-1;}
static void tiles(void *file,int bg,int off,int pal){
    assert(file==path);calls[n++]=bg;calls[n++]=off;calls[n++]=pal;
}
#define load_tiles tiles
#define Ov002_SetCardTextView(x) (calls[n++]=x)
#define Ov002_HideDuelStatus() (opened=6)
#define Ov002_StartPhaseBanner(p) (opened=3)
#define Ov002_StartNextTurnBanner(p) (opened=4)
#define banner(i,k) (opened=3+(k))
static void close_fx(void *p){(void)p;abort();}
#define pc_close_board_effect close_fx
static void Ov002_StartRoundBanner(PcFieldSequence *p,CloseBoardEffect f){assert(p->state==1 && f==close_fx); opened=1;}
static void Ov002_StartOpeningBanner(CloseBoardEffect f){assert(f==close_fx);opened=2;}
#define Ov002_StartRoundBanner(p) (opened=1)
#define Ov002_StartOpeningBanner() (opened=2)
#define pc_open_round test_round
#define Ov002_AnimateRoundBanner test_step
#define Ov002_StartDuelBannerMode test_entry
void test_round(PcFieldSequence *,int,int,CloseBoardEffect);
/* SOURCES */
typedef struct {
    PcFieldSequence state;
    unsigned char io[8192],a[16],b[16];
    int sound,mode,count,args[16];
    char file[96];
} Result;
static Result run(int pc,int mode,int index,int seed,int frame,PcFieldSequence p){
    Result r={0};
    memset(host_io,seed,8192);
    memset(gOv002_MainBg2Transform,seed,16);memset(gOv002_MainBg3Transform,seed,16);
    memset(path,0,sizeof path); memset(calls,0,sizeof calls); n=snd=opened=0;
    gOv002_DuelScene[200]=seed&1;
    if(frame){
        if(pc)Ov002_AnimateRoundBanner(&p,Sound_PlayEffect,close_fx);
        else eur_start(&p);
    }else{
        if(pc)Ov002_StartDuelBannerMode(&p,mode,index);
        else eur_enter((int *)&p,mode,index);
    }
    r.state=p;r.mode=opened;r.sound=snd;r.count=n;
    memcpy(r.io,host_io,8192);memcpy(r.a,gOv002_MainBg2Transform,16);memcpy(r.b,gOv002_MainBg3Transform,16);
    memcpy(r.file,path,sizeof path);memcpy(r.args,calls,sizeof calls);
    return r;
}
int main(void){
    int n=0;
    for(int seed=0;seed<256;seed++){
        PcFieldSequence p={1,0,0,0};
        for(int frame=0;frame<114;frame++){
            Result a=run(0,0,0,seed,1,p),b=run(1,0,0,seed,1,p);
            assert(!memcmp(&a,&b,sizeof a));p=a.state;n++;
        }
        assert(p.state==2 && !p.timer && !p.step);
        for(int mode=0;mode<=11;mode++)for(int i=0;i<6;i++){
            p=(PcFieldSequence){99,66,33,22};
            Result a=run(0,mode,i,seed,0,p),b=run(1,mode,i,seed,0,p);
            assert(!memcmp(&a,&b,sizeof a));n++;
        }
    }
    printf("%d field pairs\n",n);
}
