/* Compare raw EUR halfwords and logical slot indices with the host owners.
 * No 32-bit word is ever used to store a host address. */
#include "script_lifecycle.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ScriptObject_GetValue eur_get
#define ScriptObject_WriteLocalValue eur_set
#include "../../src/main/ScriptObject_GetValue.c"
#include "../../src/main/ScriptObject_WriteLocalValue.c"
#undef ScriptObject_GetValue
#undef ScriptObject_WriteLocalValue

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
_Static_assert(offsetof(PcScriptState,values)==12 && sizeof(short)==2,"host prefix");
_Static_assert(sizeof(PcScriptEntry)==24 && offsetof(PcScriptSlot,entries)==48 && sizeof(PcScriptSlot)==48+128*24,"slot stride");
_Static_assert(offsetof(PcScriptPlayer,slots)==56,"host alignment");
static int variables(void) {
    unsigned short raw[37]={1,2,3,4};
    PcScriptState s={0};
    unsigned sentinel=9;
    s.pc=s.active[0]=s.stack[3]=&sentinel;
    s.timer=0x2184;
    raw[36]=0x913a;
    for (unsigned v=0;v<=65535;v++) {
        for (int i=0;i<32;i++) {
            unsigned word=0xf3010000u | ((v+7919*i)&65535);
            CHECK(ScriptObject_WriteLocalValue(&s,i,word)==eur_set(raw,i,word));
            CHECK(ScriptObject_GetValue(&s,i)==eur_get(raw,i));
            CHECK(!memcmp(s.values,raw+4,sizeof s.values));
        }
        CHECK(s.pc==&sentinel && s.timer==0x2184 && raw[36]==0x913a);
        CHECK(s.active[0]==&sentinel && s.stack[3]==&sentinel);
    }
    return 0;
}
static void *seen;
static void capture(void *arg) { seen=arg; }
static int slots(void) {
    PcScriptPlayer *p=&gScriptPlayer;
    unsigned words[8][128];
    for (int i=0;i<3;i++) CHECK(ScriptPlayer_SetOption(i,0x71+i)==1);
    for (int i=0;i<7;i++) CHECK(ScriptPlayer_SetObjectLimit(i,91+i)==1);
    for (int i=0;i<3;i++) CHECK(ScriptPlayer_GetOption(i)==0x71+i && p->options[i]==0x71+i);
    for (int i=0;i<7;i++) CHECK(p->sizes[i]==91+i);
    CHECK(!p->state && !p->users && !p->current);
    for (int n=0;n<8;n++) {
        PcScriptSlot *slot=&p->slots[n];
        p->current=n;
        CHECK(Script_GetCurrent()==slot);
        p->state=1;
        CHECK(!Script_IsOpen(slot) && !Script_Start(slot) && !ScriptPlayer_PauseUpdates(slot));
        CHECK(!Script_SetRequestFlags(1<<n) && slot->unk8==(1<<n));
        slot->script=words[n];
        slot->flag0=slot->events=1;
        slot->rest=0x1234+n;
        p->state=0;
        CHECK(ScriptPlayer_PauseUpdates(slot) && !p->state);
        CHECK(Script_IsOpen(slot) && Script_Start(slot) && p->state==1 && !slot->flag0);
        CHECK(ScriptPlayer_PauseUpdates(slot) && p->state==2 && slot->flag0);
        CHECK(slot->events && (int)slot->rest==0x1234+n);
        CHECK(Script_SetRequestFlags(0x4100) && slot->unk8==(0x4100|(1<<n)));
        CHECK(Script_SetCloseCallback(slot,capture,&words[n][127])==1);
        for (int i=0;i<128;i++) {
            slot->entries[i]=(PcScriptEntry){i%7,&words[n][i],&words[n][127-i]};
            slot->count=i;
            CHECK(!Script_FindObject(slot,i%7,i/7));
            slot->count++;
            CHECK(Script_FindObject(slot,i%7,i/7)==&words[n][i]);
        }
    }
    for (int n=0;n<8;n++) {
        PcScriptSlot *slot=&p->slots[n];
        CHECK(slot->script==words[n] && slot->callback==capture && slot->count==128);
        slot->callback(slot->arg);
        CHECK(seen==&words[n][127]);
        for (int i=0;i<128;i++) {
            CHECK(Script_FindObject(slot,i%7,i/7)==&words[n][i]);
            CHECK(slot->entries[i].unk==&words[n][127-i]);
        }
        CHECK(!Script_FindObject(slot,0,-1) && !Script_FindObject(slot,8,0));
    }
    *p=(PcScriptPlayer){0};
    return 0;
}
extern int Script_UpdateAll(PcScriptPlayer *);
extern unsigned Script_GetFrame(void);
static int requests(void) {
    PcScriptPlayer *p=&gScriptPlayer;
    unsigned stop=0xf0000000;
    for (int n=0;n<8;n++) for (int mask=0;mask<16;mask++) {
        *p=(PcScriptPlayer){.users=2,.state=1};
        PcScriptSlot *slot=&p->slots[n], *paused=&p->slots[n^1];
        paused->script=&stop;
        paused->flag0=1;
        paused->unk8=1;
        slot->script=&stop;
        slot->unk8=mask;
        seen=NULL;
        CHECK(Script_SetCloseCallback(slot,capture,slot));
        /* Closing must never release a test stack object. Exercise the
         * two command timers on the other requests. */
        PcScriptState a={.pc=&stop}, b={.pc=&stop};
        if (!(mask&1)) {
            slot->count=2;
            slot->entries[0].ptr=&a;
            slot->entries[1].ptr=&b;
        }
        unsigned frame=Script_GetFrame();
        CHECK(Script_UpdateAll(p) && p->current==8 && Script_GetFrame()==frame+1);
        CHECK(paused->script==&stop && paused->unk8==1 && !slot->unk8);
        if (mask&1) {
            CHECK(seen==slot && p->users==1 && !slot->script && !slot->callback);
        } else {
            CHECK(!seen && p->users==2 && slot->script==&stop);
            CHECK(a.timer==1 && b.timer==!(mask&8));
            int pause=(mask&2) && !(mask&4);
            CHECK(slot->flag0==pause && p->state==1+pause);
        }
    }
    *p=(PcScriptPlayer){0};
    return 0;
}
int main(void) {
    CHECK(!variables() && !slots() && !requests());
    puts("Script state: 2097152 EUR round trips, 8 slots, 1024 entries, 128 requests");
    return 0;
}
