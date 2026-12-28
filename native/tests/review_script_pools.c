/* Exercise the actual pool providers, leaving command dispatch to resource-eur. */
#include "script_data.h"
#include "script_camera.h"
#include "script_light.h"
#include "card_pool.h"
#include "script_sprite.h"
#include "script_screen.h"
#include "resources.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#define PREFIX(T) _Static_assert(offsetof(T,state)==0,#T)
PREFIX(PcCameraScript);
PREFIX(PcLightScript);
PREFIX(PcCardObject);
PREFIX(PcScriptBg);
PREFIX(PcScriptSprite);
PREFIX(PcScreenScript);
static const size_t stride[]={0,sizeof(PcCameraScript),sizeof(PcLightScript),
    sizeof(PcCardObject),sizeof(PcScriptBg),sizeof(PcScriptSprite),sizeof(PcScreenScript)};
static const size_t alignment[]={0,_Alignof(PcCameraScript),_Alignof(PcLightScript),
    _Alignof(PcCardObject),_Alignof(PcScriptBg),_Alignof(PcScriptSprite),_Alignof(PcScreenScript)};

extern unsigned char host_io[8192];
/* EUR 0202a998 is called on both init and finish, even if already empty. */
static int finish_screen(void) {
    unsigned short seeds[2][6]={{0xffff,0x8991,0xffff,0x89df,0x3f3f,0x4010},
                                {0xe008,0x1234,0x0040,0x4091,0x0071,0x8008}};
    const int offsets[]={0,2,0x48,0x4a,0x50,0x6c};
    for (int i=0;i<2;i++)
        for (int j=0;j<6;j++)
            memcpy(host_io+4096*i+offsets[j],&seeds[i][j],2);
    CHECK(pc_script_pools.finish[6]());
    for (int i=0;i<2;i++) {
        unsigned short *s=seeds[i];
        s[0]&=0x1fff;
        s[2]=(s[2]&0xc0c0)|0x2020;
        s[3]=(s[3]&0xffc0)|0x20;
        s[4]=s[5]=0;
        for (int j=0;j<6;j++)
            CHECK(!memcmp(host_io+4096*i+offsets[j],&s[j],2));
    }
    return 0;
}
static int run(int kind,int count) {
    const PcScriptPools *ops=&pc_script_pools;
    int before=duel_live_bytes(0);
    CHECK(ops->init[kind](count)==1);
    CHECK(duel_live_bytes(0)-before==(int)(stride[kind]*count));
    PcScriptState *slots[16];
    unsigned commands[17];
    for (int i=0;i<17;i++) commands[i]=0xf0000000u;
    for (int i=0;i<count;i++) {
        PcScriptState *s=slots[i]=ops->create[kind](commands+i);
        CHECK(s && s->pc==commands+i && !((uintptr_t)s%alignment[kind]));
        CHECK((uintptr_t)s==(uintptr_t)slots[0]+stride[kind]*i);
        CHECK(!s->timer && !s->values[0] && !s->values[31]);
        s->values[31]=17+i;
        s->timer=78+i;
        if (kind==1) {
            PcCameraScript *o=(void *)s;
            CHECK(o->active && o->visible && o->move_eye.id==-1 && o->move_offset.id==-1);
        } else if (kind==2) {
            PcLightScript *o=(void *)s;
            for (int j=0;j<4;j++) CHECK(o->slots[j].color==pc_light_defaults()->colors[j]);
        } else if (kind==6) {
            PcScreenScript *o=(void *)s;
            CHECK(o->active && o->s0.id==-1 && o->s1.id==-1 && o->s2.id==-1 && o->s3.id==-1);
        }
    }
    CHECK(!ops->create[kind](commands+16));
    for (int i=count-1;i>=0;i--) {
        CHECK(slots[i]->pc==commands+i && slots[i]->timer==78+i && slots[i]->values[31]==17+i);
        CHECK(ops->release[kind](slots[i]) && !slots[i]->pc);
        CHECK(!ops->release[kind](slots[i]));
        CHECK(ops->create[kind](commands+16)==slots[i]);
        CHECK(!slots[i]->values[31] && !slots[i]->timer && slots[i]->pc==commands+16);
    }
    for (int i=0;i<count;i++) CHECK(ops->release[kind](slots[i]));
    if (kind==6) {
        CHECK(!finish_screen());
        CHECK(!finish_screen());
    } else CHECK(ops->finish[kind]());
    CHECK(duel_live_bytes(0)==before);
    return 0;
}
#include "review_visuals.inc"

int main(int argc,char **argv) {
    CHECK(argc==2 && duel_script_data_load(argv[1]));
    CHECK(ScriptPlayer_SetOption(0,0));
    for (int kind=1;kind<=6;kind++)
        for (int count=1;count<=16;count++) CHECK(!run(kind,count));
    puts("6 pools, 96 lifetimes, 816 slots released and reused");
    CHECK(!planes() && !requests_bg() && !release_visuals());
    CHECK(!light_words() && !screen_words());
    CHECK(!setup_bg() && !scroll_bg() && !fade_tests());
    puts("10240 plane changes, 655360 priorities, 256 requests, 768 teardowns");
    return 0;
}
