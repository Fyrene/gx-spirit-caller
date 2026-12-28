#undef NDEBUG
#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
static int available,attempts;
static void *try_planes(size_t count,size_t size){
    assert(count*size==0x3000);
    attempts++;
    return available?calloc(count,size):NULL;
}
#define calloc try_planes
#include "effect_audio.c"
#undef calloc
static int data_021023c0,callback,decay,irq;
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
typedef uint8_t u8;
typedef uint32_t u32;
typedef int16_t s16;
#define MIi_CpuCopyFast(src,dst,n) memcpy(dst,src,n)
/* FILTERS */

static int buffers(void){
    static unsigned seed=97453;
    int checks=0;
    int16_t a[CAPTURE_FRAMES],b[CAPTURE_FRAMES],out[2*CAPTURE_FRAMES];
    State_func_0208aa98 delay={0};
    State_func_0208ac90 surround={0};
    int lengths[]={2,3,23,24,25,47,48,49,256,509,1536,CAPTURE_FRAMES};
    pc_effect_detach();
    available=1;
    archive.p=data_021023d8;
    for(int id=0;id<=4;id++){
        assert(func_020379f8(id));
        for(unsigned pass=0;pass<16;pass++)for(unsigned k=0;k<sizeof lengths/sizeof *lengths;k++){
            assert(func_020379f8(id));
            int n=lengths[k];
            for(int i=0;i<n;i++){
                seed=1664525u*seed+1013904223u;
                out[2*i]=a[i]=(int16_t)(seed>>16);
                out[2*i+1]=b[i]=(int16_t)seed;
            }
            if(id==1)eur_func_0208ac90(a,b,n*2,&surround);
            if(id==2)eur_func_0208aa98(a,b,n*2,&delay);
            if(id==3)eur_func_0208aa50(a,b,n*2);
            filter_stereo(out,n);
            for(int i=0;i<n;i++)assert(out[2*i]==a[i] && out[2*i+1]==b[i]);
            if(id==1)assert(!memcmp(history,surround.history,sizeof surround.history));
            if(id==2)assert(!memcmp(history,delay.history,sizeof delay.history));
            checks++;
        }
    }
    /* One frame is shorter than the minimum safe EUR input. Split a
     * saturated two-frame history over consecutive native callbacks. */
    assert(func_020379f8(1));
    int16_t one[]={32767,-32768};
    filter_stereo(one,1);
    assert(one[0]==32767 && one[1]==-32768 && !history[0] && history[1]==32767);
    int16_t silent[2*(CAPTURE_FRAMES+1)];
    assert(!pc_audio_stereo(silent,CAPTURE_FRAMES+1));
    for(unsigned i=0;i<sizeof silent/sizeof *silent;i++)
        assert(silent[i]==(i==2?32767:i==3?-32767:0));
    assert(!history[0] && !history[1]);
    pc_effect_detach();
    return checks;
}
int main(void){
    int same=0,previously_unsupported=0,resource=0;
    for(int attached=0;attached<=1;attached++)for(int rev=-1;rev<=1;rev++)
    for(int old=-1;old<=3;old++)for(int id=0;id<=4;id++)for(available=0;available<=1;available++){
        pc_effect_detach();
        archive.p=attached?data_021023d8:NULL;
        gSound.handle=(void*)archive.p;
        reverb=gSound.field10=rev;
        capture=data_020fe480=capture_mode=data_021023c0=old;
        if(old>=0){planes=calloc(2,sizeof *planes);assert(planes);}
        callback=old;decay=old==1?0x3000:0;
        memset(history,7,sizeof history);
        memset(data_021023d8,7,sizeof data_021023d8);
        assert(pc_capture_active()==(old>=0 || rev>=0));
        attempts=0;
        int a=original(id),b=func_020379f8(id);
        assert(!irq && a==b && capture==data_020fe480 && capture_mode==data_021023c0);
        assert(!memcmp(history,data_021023d8,sizeof history));
        assert(pc_capture_active()==(old>=0 || rev>=0 || a));
        assert(attempts==(attached && rev<0 && old<0));
        if(attached && rev<0){
            assert(decay==(id==1?0x3000:0) && callback==(id==4?0:id));
            if(id==2 || id==4)previously_unsupported++;
            else if(old<0 && !available)resource++;
        }
        same++;
    }
    assert(same==300 && previously_unsupported==20 && resource==3);
    pc_effect_detach();
    archive.p=data_021023d8;
    gSound.handle=data_021023d8;
    reverb=gSound.field10=capture=data_020fe480=capture_mode=data_021023c0=-1;
    memset(data_021023d8,0,sizeof data_021023d8);
    int sequence[]={2,2,2,1,1,3,0,4,0x10001,0xffff,2,-3,3};
    for(unsigned i=0;i<sizeof sequence/sizeof *sequence;i++){
        available=i>=2 && i!=10;
        int id=sequence[i];
        int a=original(id),b=func_020379f8(id);
        assert(a==b && capture==data_020fe480 && capture_mode==data_021023c0);
        assert(!memcmp(history,data_021023d8,sizeof history));
        if(a){memset(history,5,sizeof history);memset(data_021023d8,5,sizeof data_021023d8);}
    }
    printf("capture %d matching transitions, %d retries/switches, %d synthetic buffers\n",
           same,(int)(sizeof sequence/sizeof *sequence),buffers());
    assert(!planes && !pc_capture_active() && !func_020379f8(1));
}
