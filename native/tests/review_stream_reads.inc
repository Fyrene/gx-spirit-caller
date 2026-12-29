#undef NDEBUG
#include <assert.h>
#include "effect_audio.c"

extern int Sound_WakeAndCheckLoadOrLowBufferThunk(void *);
static int gSoundLoaderThread,gSoundStreamMutex,wakes,held;
static unsigned short gSoundLoadState,gSoundLoadState_IsBusy;
static void OS_WakeupThreadDirect(int *p){assert(p==&gSoundLoaderThread);wakes++;}
static void OS_LockMutex(int *p){assert(!held && p==&gSoundStreamMutex);held=1;}
static void OS_UnlockMutex(int *p){assert(held && p==&gSoundStreamMutex);held=0;}
/* REFERENCE */

static Sub counters[8];
static int compare(int wake){
    for(int i=0;i<4;i++){
        Stream *s=streams+i;
        int live=s->length && s->effect.voice.state>=0;
        counters[i].f04=s->produced;
        counters[i].f24=(s->phase/PC_EFFECT_HZ)/512;
        gSoundStreamPlayers[i]=(Obj){.f78=counters+i,.fc1=1,.fb0=live?
            (512u*s->produced>=s->length?0x8002:0x8000):0};
    }
    wakes=0;
    int a=reference_busy(wake);
    int b=Sound_WakeAndCheckLoadOrLowBufferThunk((void *)(uintptr_t)wake);
    assert(a==b && wakes==!!wake && !held);
    for(int i=0;i<4;i++){
        unsigned ready=counters[i].f04;
        if(wake && gSoundStreamPlayers[i].fb0==0x8000 && ready<(unsigned)counters[i].f24+7)
            ready++;
        assert(streams[i].produced==ready);
    }
    return b;
}

#include "tests/review_impulse_bank.h"
int main(void){
    int blocked=0,passed=0;
    static const int8_t zeros[8192];
    for(int key=0;key<10000;key++)for(int wake=0;wake<2;wake++){
        int n=key;
        for(int i=0;i<4;i++,n/=10){
            int state=n%10;
            streams[i]=(Stream){.left=zeros,.right=zeros,.length=state==9?512:sizeof zeros,
                .produced=state==9?1:state%8,.effect.voice.state=state==8?-1:i};
        }
        if(compare(wake))blocked++;else passed++;
    }
    assert(blocked==15198 && passed==4802);
    pc_effect_detach();
    attach_impulses(PC_EFFECT_HZ);
    PcSoundRecord r={.kind=4};
    PcSoundDriver driver=pc_effect_driver();
    for(int slot=0;slot<4;slot++)for(int poll=0;poll<=1;poll++){
        PcVoice *v=driver.load(&r,0,0x8000+slot,0,0);
        assert(v && v->state==slot && !compare(0));
        int16_t out[2*512];
        for(unsigned start=0;start<LENGTH;start+=512){
            unsigned count=LENGTH-start<512?LENGTH-start:512;
            assert(pc_audio_stereo(out,count)==count);
            for(unsigned i=0;i<count;i++){
                assert(out[2*i]==(i?0:(int)(start/512+1)*256));
                assert(out[2*i+1]==(i+1==count?-32768:0));
            }
            if(poll){
                if(!start)assert(compare(0) && compare(0));
                int tries=0;
                while(compare(1)){tries++;assert(tries<=3);}
            }
        }
        assert(v->state<0 && !compare(1));
    }
    pc_effect_detach();
    assert(!compare(1));
    printf("stream reads %d busy %d ready, 8 complete synthetic streams\n",blocked,passed);
}
