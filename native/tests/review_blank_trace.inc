#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <setjmp.h>
enum {SLOTS=8};
static struct {unsigned error;int f_c;} gSaveState;
static int checked,slot,writable,exists,failure,flushed,reset,guest;
typedef struct {int n;unsigned offset[59],len[59];} Trace;
static Trace t;
static jmp_buf halt;
static int pc_backup_write(unsigned at,const void *p,unsigned n){
    assert(t.n<59 && (n==4 || n==16));
    for(unsigned i=0;i<n;i++)assert(!((const unsigned char*)p)[i]);
    t.offset[t.n]=at;t.len[t.n]=n;return ++t.n!=failure;
}
static int pc_backup_flush(void){flushed++;return failure!=60;}
static int pc_backup_writable(void){return writable;}
static int Save_ResetData(void){reset++;return 1;}
static int pc_init_guest_record(void){guest++;return 1;}
static int Wifi_EnsureUserData(void){guest++;return 1;}
static int Save_Exists(void){return exists;}
static int CARD_IsEnabled(void){return 1;}
static int OS_GetLockID(void){return 3;}
static void Cartridge_LockBackup(int id){assert(id==3);}
static void Cartridge_UnlockBackup(int id){assert(id==3);}
static void OS_ReleaseLockID(int id){assert(id==3);}
static int Save_HasError(void){return gSaveState.error;}
static void ErrorScreen_HaltOnWrite(void){longjmp(halt,1);}
static int CARDi_RequestStreamCommand(uintptr_t p,uintptr_t at,int n,int a,int b,int c,int cmd,int tries,int mode){
    assert(!a && !b && !c);
    if(cmd==6){assert(!p && n==4 && tries==1 && !mode);return 1;}
    assert(cmd==7 && tries==10 && mode==2);
    return pc_backup_write(at,(void*)p,n);
}
static int Save_GetChecksum(void *p,void *n){(void)p;(void)n;assert(0);return 0;}
static void DC_StoreRange(void *p,int n){(void)p;(void)n;assert(0);}
static void Recipe_SetAvailable(int a,int i,int value){assert(!a && (unsigned)i<50 && (unsigned)value<=1);}
/* SOURCES */
static int run(int port){
    t=(Trace){0};gSaveState.error=0;slot=gSaveState.f_c=4;reset=guest=flushed=0;
    if(setjmp(halt))return -1;
    return port?Save_DeleteAll():original();
}
int main(void){
    checked=writable=1;
    for(exists=0;exists<=1;exists++){
        for(failure=0;failure<=(exists?60:0);failure++){
            int a=run(0);Trace ref=t;
            assert(reset==1 && guest==1 && (a==1?gSaveState.f_c==-1:gSaveState.f_c==4));
            int b=run(1);
            assert(reset==1 && guest==1 && (b?slot==-1:slot==4));
            if(!failure)assert(a==1 && b==1 && !memcmp(&t,&ref,sizeof t) && t.n==59*exists);
            else{
                assert(!b && a==(failure==60?1:-1) && t.n==(failure==60?59:failure));
                assert(ref.n==(failure<8?8:t.n));
                for(int i=0;i<t.n;i++)assert(t.offset[i]==ref.offset[i] && t.len[i]==ref.len[i]);
            }
        }
    }
    exists=1;failure=0;
    for(int i=0;i<3;i++){
        checked=i&1;writable=i>>1;
        assert(run(0)==1 && t.n==59);
        assert(!run(1) && !reset && !guest && !t.n && !flushed);
    }
    puts("memory-only 2 matching traces, 59 write failures, 1 flush failure, 3 guarded refusals");
}
