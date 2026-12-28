#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "io_clock.c"
_Alignas(unsigned short) char data_021a66d0[2],data_021a66c0[2];
void *data_021a63cc,*data_021a524c;
static int busy,first,calls,fail;
static unsigned line(void){return calls++ ? 0u : (unsigned)first;}
int func_02037a70(void *p){assert(p==(void *)1);return busy;}
typedef struct {int n,events[96],result; unsigned char bytes[8192];} Trace;
static Trace t;
void OS_Sleep(int n){assert(n==1 && t.n<96);t.events[t.n++]=-1;}
int func_01ff8000(int *p,int off,void *buf,int size){
    assert(*p==1 && off>=0 && size>0 && off+size<=8192 && buf==t.bytes+off && t.n<96);
    t.events[t.n++]=size;
    if(fail==off){fail=-1;return 0;}
    memset(buf,1+off/512,size);
    return 1;
}
#define func_02038984 observed
/* Minimal empty SDAT. Attach without starting capture, then switch
 * the real native provider between an idle and an occupied channel. */
static void set_capture(int enabled){
    static const unsigned char bank[116]={
        [0]='S','D','A','T',[8]=116,[24]=64,[28]=40,[32]=104,[36]=12,
        [64]='I','N','F','O',[104]='F','A','T',' '
    };
    pc_effect_detach();
    assert(!func_02088d7c() && !func_020379f8(0));
    assert(pc_effect_attach(bank,sizeof bank) && !func_02088d7c());
    if(enabled)assert(func_020379f8(1) && func_02088d7c() &&
                      func_020379f8(3) && func_02088d7c() && func_020379f8(0));
    data_021a524c=enabled?&t:NULL;
}
/* SOURCES */
#undef func_02038984
static int wait_flag,parts;
static int record_part(int *pos,void *buf,int len,int wait){
    assert(*pos>0 && buf && len>0 && wait==wait_flag);
    parts++;
    return len;
}
#define func_02038984 record_part
#define File_Read read_parts
#include "../src/main/File_Read.c"
#undef File_Read
#undef func_02038984
static Trace run(int eur,int pos,int len,int wait,int error){
    calls=0;fail=error;memset(&t,0,sizeof t);
    t.result=(eur?eur_func_02038984:observed)(&pos,t.bytes,len,wait);
    return t;
}
int main(void){
    int same=0,different=0,flags[3]={0},locks=0,pointers=0;
    for(int stage=0;stage<3;stage++){
        if(stage==1)card_begin_batch();
        if(stage==2)card_finish_frame();
        for(unsigned v=0;v<32;v++){
            alarm_ready=v&1;
            thread_ready=(v>>1)&1;
            tick_ready=(v>>2)&1;
            *(unsigned short*)data_021a66d0=v&1;
            data_021a63cc=v&2?&t:NULL;
            *(unsigned short*)data_021a66c0=(v>>2)&1;
            set_capture(v&8);
            busy=v>>4;
            flags[0]+=OS_IsAlarmAvailable()!=eur_OS_IsAlarmAvailable();
            flags[1]+=OS_IsThreadAvailable()!=(eur_OS_IsThreadAvailable()!=NULL);
            flags[2]+=func_020931e8()!=eur_func_020931e8();
            wait_flag=eur_OS_IsThreadAvailable() && eur_func_020931e8() && eur_OS_IsAlarmAvailable();
            for(int offset=0;offset<512;offset++){
                strm_t file={.pos=512+offset};
                parts=0;
                assert(read_parts(&file,t.bytes,513)==513 && parts==1+!!offset);
            }
            locks+=func_02037ab8((void*)1)!=eur_func_02037ab8((void*)1);
            pointers+=func_02088d7c()!=(eur_func_02088d7c()!=NULL);
        }
    }
    assert(!flags[0] && !flags[1] && !flags[2] && locks==48 && !pointers);
    for(unsigned i=0;i<65536;i++){
        alarm_ready=i;tick_ready=65535-i;
        memcpy(data_021a66d0,&alarm_ready,2);
        memcpy(data_021a66c0,&tick_ready,2);
        assert(OS_IsAlarmAvailable()==eur_OS_IsAlarmAvailable());
        assert(func_020931e8()==eur_func_020931e8());
    }
    busy=0;
    int lengths[]={0,1,511,512,513,1024,4097,8192};
    for(int mode=0;mode<2;mode++){
        set_capture(mode);
        for(first=0;first<263;first++)
        for(int wait=0;wait<2;wait++)for(int pos=0;pos<2;pos++)for(int i=0;i<8;i++)
        for(int err=-1;err<=0;err++){
            Trace a=run(1,pos,lengths[i],wait,err),b=run(0,pos,lengths[i],wait,err);
            if(mode && pos && i && !err){assert(a.result==lengths[i] && b.result==-1);different++;}
            else {assert(!memcmp(&a,&b,sizeof a));same++;}
        }
    }
    assert(different==3682 && same==29982);
    printf("service %d equal %d retry differences, 96 availability triples and 49152 wait decisions equal, 96 capture states equal, 48 lock differences\n",same,different);
}
