#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define card_has_span simulated_span
/* Pair the original and native thunks against the same wake observer.
 * review_stream_reads.inc separately exercises the linked provider. */
#define Sound_WakeAndCheckLoadOrLowBuffer observed_delegate
#include "io_clock.c"
static int missing, failures, refusals;
int simulated_span(int pos,int off,int len){
    assert(pos==1 && off>=0 && len>0 && off+len<=8192);
    return !missing;
}
_Alignas(unsigned short) char gOsAlarmAvailable[2],gOSi_IsTickInitialised[2];
void *gOsThreadAvailable,*gNNSi_SndCaptureState;
static int busy,first,calls,fail;
static unsigned line(void){return calls++ ? 0u : (unsigned)first;}

typedef struct {int n,events[96],result; unsigned char bytes[8192];} Trace;
static Trace t;
static int delay,remaining_delay;
int Sound_WakeAndCheckLoadOrLowBuffer(void *p){
    assert(p==(void *)1);
    if(!delay)return busy;
    assert(t.n<96);
    t.events[t.n++]=-2;
    if(!remaining_delay)return 0;
    remaining_delay--;
    return 1;
}
void OS_Sleep(int n){assert(n==1 && t.n<96);t.events[t.n++]=-1;}
int File_ReadRomLocked(int *p,int off,void *buf,int size){
    assert(*p==1 && off>=0 && size>0 && off+size<=8192 && buf==t.bytes+off && t.n<96);
    t.events[t.n++]=size;
    if(fail==off && refusals>0){refusals--;return 0;}
    memset(buf,1+off/512,size);
    return 1;
}
#define File_ReadInTimedChunks observed
/* Minimal empty SDAT. Attach without starting capture, then switch
 * the real native provider between an idle and an occupied channel. */
static void set_capture(int enabled){
    static const unsigned char bank[116]={
        [0]='S','D','A','T',[8]=116,[24]=64,[28]=40,[32]=104,[36]=12,
        [64]='I','N','F','O',[104]='F','A','T',' '
    };
    pc_effect_detach();
    assert(!Snd_IsCaptureActive() && !Sound_SetCaptureEffect(0));
    assert(pc_effect_attach(bank,sizeof bank) && !Snd_IsCaptureActive());
    if(enabled)assert(Sound_SetCaptureEffect(1) && Snd_IsCaptureActive() &&
                      Sound_SetCaptureEffect(3) && Snd_IsCaptureActive() && Sound_SetCaptureEffect(0));
    gNNSi_SndCaptureState=enabled?&t:NULL;
}
/* SOURCES */
#undef Sound_WakeAndCheckLoadOrLowBuffer
#undef File_ReadInTimedChunks
static int wait_flag,parts;
static int record_part(int *pos,void *buf,int len,int wait){
    assert(*pos>0 && buf && len>0 && wait==wait_flag);
    parts++;
    return len;
}
#define File_ReadInTimedChunks record_part
#define File_Read read_parts
#include "../src/main/File_Read.c"
#undef File_Read
#undef File_ReadInTimedChunks
static Trace run(int eur,int pos,int len,int wait,int error){
    calls=0;remaining_delay=delay;refusals=failures;fail=error;memset(&t,0,sizeof t);
    t.result=(eur?eur_File_ReadInTimedChunks:observed)(&pos,t.bytes,len,wait);
    return t;
}
int main(void){
    int same=0,retries=0,flags[3]={0},locks=0,pointers=0;
    for(int stage=0;stage<3;stage++){
        if(stage==1)card_begin_batch();
        if(stage==2)card_finish_frame();
        for(unsigned v=0;v<32;v++){
            alarm_ready=v&1;
            thread_ready=(v>>1)&1;
            tick_ready=(v>>2)&1;
            *(unsigned short*)gOsAlarmAvailable=v&1;
            gOsThreadAvailable=v&2?&t:NULL;
            *(unsigned short*)gOSi_IsTickInitialised=(v>>2)&1;
            set_capture(v&8);
            busy=v>>4;
            flags[0]+=OS_IsAlarmAvailable()!=eur_OS_IsAlarmAvailable();
            flags[1]+=OS_IsThreadAvailable()!=(eur_OS_IsThreadAvailable()!=NULL);
            flags[2]+=Os_IsTickInitialised()!=eur_Os_IsTickInitialised();
            wait_flag=eur_OS_IsThreadAvailable() && eur_Os_IsTickInitialised() && eur_OS_IsAlarmAvailable();
            for(int offset=0;offset<512;offset++){
                strm_t file={.pos=512+offset};
                parts=0;
                assert(read_parts(&file,t.bytes,513)==513 && parts==1+!!offset);
            }
            locks+=Sound_WakeAndCheckLoadOrLowBufferThunk((void*)1)!=eur_Sound_WakeAndCheckLoadOrLowBufferThunk((void*)1);
            pointers+=Snd_IsCaptureActive()!=(eur_Snd_IsCaptureActive()!=NULL);
        }
    }
    assert(!flags[0] && !flags[1] && !flags[2] && !locks && !pointers);
    for(unsigned i=0;i<65536;i++){
        alarm_ready=i;tick_ready=65535-i;
        memcpy(gOsAlarmAvailable,&alarm_ready,2);
        memcpy(gOSi_IsTickInitialised,&tick_ready,2);
        assert(OS_IsAlarmAvailable()==eur_OS_IsAlarmAvailable());
        assert(Os_IsTickInitialised()==eur_Os_IsTickInitialised());
    }
    busy=0;failures=1;
    int lengths[]={0,1,511,512,513,1024,4097,8192};
    for(int mode=0;mode<2;mode++){
        set_capture(mode);
        for(first=0;first<263;first++)
        for(int wait=0;wait<2;wait++)for(int pos=0;pos<2;pos++)for(int i=0;i<8;i++)
        for(int err=-1;err<=0;err++){
            Trace a=run(1,pos,lengths[i],wait,err),b=run(0,pos,lengths[i],wait,err);
            assert(!memcmp(&a,&b,sizeof a));same++;
            if(mode && pos && i && !err){assert(a.result==lengths[i]);retries++;}
        }
    }
    assert(retries==3682 && same==33664);
    int later=0;
    for(int mode=0;mode<2;mode++){
        set_capture(mode);
        for(first=0;first<263;first++)for(int wait=0;wait<2;wait++)
        for(failures=1;failures<=3;failures++)for(int offset=0;offset<8192;offset+=512){
            Trace a=run(1,1,8192,wait,offset),b=run(0,1,8192,wait,offset);
            assert(!memcmp(&a,&b,sizeof a));
            if(mode){
                assert(!refusals && b.result==8192);
                later++;
            }
        }
    }
    int contention=0;
    for(delay=1;delay<=4;delay++)for(first=0;first<263;first++)for(int wait=0;wait<2;wait++){
        Trace a=run(1,1,1537,wait,512),b=run(0,1,1537,wait,512);
        assert(!remaining_delay && !refusals && b.result==1537 && !memcmp(&a,&b,sizeof a));
        contention++;
    }
    assert(contention==2104);
    delay=0;
    missing=1;first=0;failures=1;
    Trace bad=run(0,1,1024,1,512);
    assert(bad.result==-1 && bad.n==2 && bad.bytes[511] && !bad.bytes[512]);
    printf("service %d equal including %d retries, %d capture failure sequences, "
           "2104 busy sequences, 96 availability triples and 49152 wait decisions equal, 96 capture states equal, "
           "96 delegated lock decisions equal\n",same,retries,later);
}
