#undef NDEBUG
#include <assert.h>
#include "effect_audio.c"
static int data_021023c0,callback,decay,irq,available;
static unsigned char data_021023d8[192];
enum {func_0208ae30,func_0208ac90,func_0208aa98,func_0208aa50};
static void SNDi_SetSurroundDecay(int x){decay=x;}
static int OS_DisableIrq(void){assert(!irq);irq=1;return 0;}
static void OS_RestoreIrq(int old){assert(irq && !old);irq=old;}
static void MIi_CpuClear16(int x,void *p,int n){assert(irq && n==192);memset(p,x,n);}
/* ORIGINAL */
mgr_020379f8_t gSound;
short data_020fe480;
int func_0208afac(void *handle,int flags,int id){
    assert(handle==gSound.handle && flags==0x3000);
    func_0208aec8(id);
    return available;
}
int main(void){
    int same=0,unsupported=0,resource=0;
    for(int attached=0;attached<=1;attached++)for(int rev=-1;rev<=1;rev++)
    for(int old=-1;old<=3;old++)for(int id=0;id<=4;id++)for(available=0;available<=1;available++){
        archive.p=attached?data_021023d8:NULL;
        gSound.handle=(void*)archive.p;
        reverb=gSound.field10=rev;
        capture=data_020fe480=data_021023c0=old;
        callback=old;decay=old==1?0x3000:0;
        history[0]=history[1]=7;
        memset(data_021023d8,7,sizeof data_021023d8);
        assert(pc_capture_active()==(old>=0 || rev>=0));
        int a=original(id),b=func_020379f8(id);
        assert(pc_capture_active()==(old>=0 || rev>=0 || b));
        assert(!irq);
        if(!attached || rev>=0){
            assert(!a && !b && capture==old && data_020fe480==old && history[0]==7 && data_021023d8[0]==7);
            same++;
        }else{
            assert(decay==(id==1?0x3000:0) && callback==(id==4?0:id));
            assert(data_021023d8[0]==(old==id?7:0));
            if(id==2 || id==4){assert(!b && capture==old && a==(old>=0 || available));unsupported++;}
            else if(old<0 && !available){assert(!a && b && data_020fe480<0 && capture==id);resource++;}
            else {assert(a && b && capture==data_020fe480 && history[0]==data_021023d8[0] && history[1]==history[0]);same++;}
        }
    }
    assert(same==277 && unsupported==20 && resource==3);
    printf("capture %d matching transitions %d unsupported probes %d unavailable starts\n",same,unsupported,resource);
}
