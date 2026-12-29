#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "sound.c"
typedef unsigned char u8;
typedef struct {char pad[0x68];unsigned short flags;signed char state;char rest[4];signed char priority;} Entry;
static struct {int flags,status,current;} gSound;
static PcVoice voices[28];
static PcSoundRecord records[8];
_Alignas(void *) static u8 gSoundEntries[28*120],*gSound_MusicEntries[4],*partners[4];
#define W(p,o) (*(int*)((p)+(o)))
#define H(p,o) (*(unsigned short*)((p)+(o)))
#define B(p,o) (*(signed char*)((p)+(o)))
static int slotof(u8 *p){return (int)(p-gSoundEntries)/120;}
static int reject,busy,release;
typedef struct {int events[128],n;} Trace;
static Trace tr;
static void record(int kind,int slot,int key,int value,int flags){
    int args[]={kind,slot,key,value,flags};
    assert(tr.n<120);memcpy(tr.events+tr.n,args,sizeof args);tr.n+=5;
}
static unsigned Sound_NormaliseSoundId(unsigned id){assert(id<8);return id|0x8100000u;}
static void Sound_StopLinkedEntries(void *p,int fade){
    int i=slotof(p);record(1,i,0,fade,0);
    if(release)gSound_MusicEntries[i]=NULL;
}
static void fade_voice(PcVoice *v,int fade){
    record(1,v->state,0,fade,0);if(release)v->state=-1;
}
static u8 *Sound_PreparePlaybackEntry(int key,int slot,int value,int flags){
    record(2,slot,key,value,flags);
    if(reject)return NULL;
    int i=slot&0x8000?slot&15:4;
    u8 *p=gSoundEntries+120*i;
    H(p,0x68)=0;W(p,0x34)=key;B(p,0x6a)=i;B(p,0x6f)=0;
    return p;
}
static PcVoice *load_voice(const PcSoundRecord *r,uint32_t key,int slot,int value,int flags){
    assert(r==records+(key&65535));record(2,slot,key,value,flags);
    if(reject)return NULL;
    int i=slot&0x8000?slot&15:4;
    voices[i]=(PcVoice){.state=i,.key=key};return voices+i;
}
static PcVoice *defer_voice(int i,uint32_t key,int value,int flags){
    record(3,i,key,value,flags);voices[i]=(PcVoice){.state=i,.key=key,.flags=0x2000};return voices+i;
}
static void Sound_InitEntry(u8 *p,int key,int id){assert(key==id);W(p,0x34)=key;}
static void Sound_DoNothing(void){
    int i=gSound.current;u8 *p=gSound_MusicEntries[i];record(3,i,W(p,0x34),H(p,0x1c),W(p,0x3c));
}
static int Sound_IsOtherEntryActive(int x){assert(!x);return busy;}
static int busy_voice(const PcVoice *v){assert(!v);return busy;}
/* ORIGINAL */
static void init(int bits,int style){
    static const int flags[]={0,0x2000,0x1000,0x200,0x600,1};
    memset(gSoundEntries,0,sizeof gSoundEntries);memset(partners,0,sizeof partners);
    gSound.current=sound.current=-1;sound.flags=gSound.flags=0xc000;
    gSound.status=sound.status=0;
    for(int i=0;i<4;i++){
        sound.music[i]=NULL;gSound_MusicEntries[i]=NULL;
        if(!(bits>>i&1))continue;
        int f=flags[(i+style)%6],key=Sound_NormaliseSoundId(i);
        u8 *p=gSound_MusicEntries[i]=gSoundEntries+120*i;
        H(p,0x68)=f;W(p,0x34)=key;B(p,0x6a)=i;B(p,0x6f)=i;
        voices[i]=(PcVoice){.state=i,.flags=f,.priority=i,.key=key};
        sound.music[i]=voices+i;
    }
    assert(Sound_UpdateCurrentMusicSlot()==pc_sound_select());
    tr=(Trace){0};
}
int main(void){
    sound.records=records;sound.first=sound.end=8;
    sound.driver=(PcSoundDriver){load_voice,fade_voice,defer_voice,busy_voice,NULL};
    int total=0;
    for(int i=0;i<8;i++){records[i].kind=1;records[i].partner=255;}
    for(int bits=0;bits<16;bits++)for(int style=0;style<6;style++)
    for(int linked=0;linked<2;linked++)for(int id=0;id<6;id++)
    for(int f=0;f<8;f++)for(int m=0;m<8;m++){
        int flags=(f&1?0x800:0)|(f&2?0x2000:0)|(f&4?0x8000:0);
        reject=m&1;busy=m>>1&1;release=m>>2;
        init(bits,style);records[id].partner=linked?7:255;
        u8 *a=original(id,flags,-1,-1);Trace expected=tr;tr=(Trace){0};
        int b=Sound_PlayMusic(id,flags,-1,-1);
        assert(b==(a?slotof(a)+1:0) && !memcmp(&tr,&expected,sizeof tr));
        assert(gSound.status==sound.status && gSound.current==sound.current);
        for(int i=0;i<4;i++){
            u8 *p=gSound_MusicEntries[i];PcVoice *v=sound.music[i];
            assert(!!p==!!v);
            if(p)assert((unsigned)W(p,0x34)==v->key && H(p,0x68)==v->flags &&
                          v->partner==(partners[i]?voices+slotof(partners[i]):NULL));
        }
        total++;
    }
    for(int f=0;f<256;f++)for(reject=0;reject<2;reject++){
        init(0,0);u8 *p=effect(2,0,77,f);Trace expected=tr;tr=(Trace){0};
        int b=Sound_PlayEffect(2,0,77,f);
        assert(b==(p?slotof(p)+1:0) && !memcmp(&tr,&expected,sizeof tr));
    }
    reject=busy=release=0;
    records[1].partner=255;
    for(unsigned mask=0;mask<=65535;mask++){
        init(0,0);
        sound.flags=gSound.flags=mask;
        sound.status=gSound.status=77;
        u8 *p=effect(2,0,77,0);
        Trace expected=tr;tr=(Trace){0};
        assert(Sound_PlayEffect(2,0,77,0)==(p?slotof(p)+1:0));
        assert(!memcmp(&tr,&expected,sizeof tr));
        tr=(Trace){0};
        u8 *q=original(1,0,0,0);
        expected=tr;tr=(Trace){0};
        assert(Sound_PlayMusic(1,0,0,0)==(q?slotof(q)+1:0));
        assert(!memcmp(&tr,&expected,sizeof tr));
        assert(gSound.status==sound.status && gSound.current==sound.current);
    }
    printf("silent slots %d music 512 effects, 65536 manager masks for both gates\n",total);
}
