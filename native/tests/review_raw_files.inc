#undef NDEBUG
#include <assert.h>
#include "card.c"
typedef struct {int a,b;} Pair;
int FSi_SendCommand(void *,int);
/* OPEN */
static Node root={.flags=2};
Path data_021a830c={.node=&root};
static int fail_open;
Node *FS_FindArchive(const unsigned char *p,int n){return n==3 && !memcmp(p,"rom",3)?&root:NULL;}
int FSi_SendCommand(void *p,int cmd){
    if(cmd==4){
        Context *ctx=p;
        assert(ctx->node==&root && !ctx->mode);
        if(strcmp((const char*)ctx->name,"a.bin"))return 0;
        *ctx->value=(Pair){1,0};
        return 1;
    }
    Self *s=p;assert(cmd==6 && s->ctx==1 && !s->rec.b);
    if(fail_open)return 0;
    int range[]={128,160,128};
    memcpy((char*)p+0x24,range,sizeof range);
    return 1;
}
static unsigned char media[256];
static int lock_failed,stage,data_0219b318;
static int OS_GetLockID(void){return lock_failed?-1:3;}
static void DC_FlushRange(void *buf,int n){assert(buf && n>=0 && !stage);stage++;}
static void CARD_LockRom(int id){assert(id==3 && stage==1);stage++;}
static void CARDi_ReadRom(int dma,int src,void *buf,int n,int cb,int arg,int async){
    assert(!dma && !cb && !arg && !async && stage==2 && src>=128 && src+n<=192);
    memcpy(buf,media+src,n);stage++;
}
static void CARD_UnlockRom(int id){assert(id==3 && stage==3);stage++;}
static void OS_ReleaseLockID(int id){assert(id==3 && stage==4);stage++;}
/* READ */
int main(void){
    count=2;
    entries[0]=(Entry){.name="a.bin",.start=128,.size=32,.data=media+128};
    entries[1]=(Entry){.name="b.bin",.start=160,.size=32,.data=media+160};
    for(int i=0;i<256;i++)media[i]=i;
    const char *names[]={"a.bin","/a.bin","missing","bad:/a.bin","\\a.bin","rom:/a.bin","rom:a.bin","rom:\\a.bin"};
    for(fail_open=0;fail_open<2;fail_open++)for(int i=0;i<8;i++){
        Self a={0},b={0};
        int x=eur_open(&a,names[i]),y=FS_OpenFile(&b,names[i]);
        assert(x==(!fail_open && (i<2 || i>=4)) && y==(i<2));
        if(x==y)assert(a.flags==b.flags && !memcmp((char*)&a+0x24,(char*)&b+0x24,12));
        if(fail_open && (i<2 || i>=4))assert(a.ctx==1 && !b.ctx);
    }
    int equal=0,cross=0,zero=0,busy=0;
    for(lock_failed=0;lock_failed<2;lock_failed++)for(int off=0;off<=64;off++)
    for(int n=0;n<=64-off;n++){
        int pos=128;
        unsigned char a[64]={0},b[64]={0};
        stage=0;
        int x=eur_read(&pos,off,a,n),y=func_01ff8000(&pos,off,b,n);
        assert(stage==(lock_failed?0:5) && pos==128);
        if(x==y){assert(!memcmp(a,b,sizeof a));equal++;}
        else if(lock_failed){assert(!x && y);busy++;}
        else if(!n)zero++;
        else {assert(off<32 && off+n>32 && x && !y);cross++;}
    }
    assert(cross==1024 && busy==1056 && zero==65 && equal==2145);
    printf("raw files 16 opens %d equal reads %d crossing %d zero %d unavailable lock\n",equal,cross,zero,busy);
}
