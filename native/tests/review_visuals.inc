/* Compare script commands with EUR register words and request ownership. */
#include <nitro/gx.h>
#include "bg_banks.h"
extern unsigned char host_palette[2048],extended_obj[2][8192];
extern unsigned char host_main_bg_ext[2][32768],host_sub_bg_ext[32768];
extern int Script_InitShared(int);
extern int Script_AllocMotionSlot(int),Script_FreeMotionSlot(int);

static int planes(void) {
    unsigned char before[8192],expected[8192];
    memcpy(before,host_io,sizeof before);
    for (int layer=-1;layer<=8;++layer) {
        PcScriptBg o={.layer=layer};
        int engine=layer>=4 ? 4096 : 0;
        for (int i=0;i<1024;++i) {
            o.active=i&1;
            o.visible=(i>>1)&1;
            host_io[engine+1]=i>>2;
            memcpy(expected,host_io,sizeof expected);
            if ((unsigned)layer<8) {
                unsigned bit=0x100u<<(layer&3),word;
                memcpy(&word,expected+engine,4);
                unsigned layers=word&0x1f00;
                word=(word&~0x1f00u)|((i&3)==3 ? layers|bit : layers&~bit);
                memcpy(expected+engine,&word,4);
            }
            CHECK(Script_UpdateBackgroundPlanes(&o)==1 && !memcmp(expected,host_io,sizeof expected));
        }
        for (int i=0;i<65536;i++) {
            o.priority=(short)i;
            unsigned short old=(unsigned short)(i*7919+55);
            unsigned pos=engine+8+2*(layer&3);
            memcpy(host_io+pos,&old,2);
            if ((unsigned)layer<8) old=(old&~3)|i;
            memcpy(expected+pos,&old,2);
            CHECK(Script_SetBackgroundPriority(&o)==1 && !memcmp(expected,host_io,sizeof expected));
        }
    }
    memcpy(host_io,before,sizeof before);
    return 0;
}

static int requests_bg(void) {
    char name[32];
    for (unsigned len=0;len<sizeof name;len++) {
        memset(name,'a'+len%26,len);
        name[len]=0;
        for (int i=0;i<8;i++) {
            CHECK(Script_InitShared(1));
            PcScriptBg o={.active=1,.visible=1,.loaded=1,.animate=1};
            o.input.name=(i&4)?name:NULL;
            o.target.a=(i&1)?123456:-1;
            o.target.b=(i&2)?32767:-1;
            CHECK(Script_QueueBackgroundLoad(&o)==1);
            const Request *r=duel_pending(0);
            int queued=(i&4) && (i&3);
            CHECK(!!r==(queued && len) && !duel_pending(1) && o.busy==queued);
            if (r) {
                CHECK(r->type==1 && !memcmp(r->name,name,len+1) && !r->data);
                CHECK(r->a==o.target.a && r->b==o.target.b && r->sub==&o.target);
                CHECK(r->callback==Script_FinishBackgroundLoad && r->arg==&o);
                r->callback(r->arg);
                CHECK(!o.busy && o.active && o.visible && o.loaded && o.animate);
            }
            CHECK(Script_InitShared(1));
        }
    }
    return 0;
}

static int release_visuals(void) {
    CHECK(Script_InitShared(1));
    int start=duel_live_bytes(0);
    for (int type=0;type<3;type++) for (int i=0;i<256;i++) {
        PcScriptBg b={.active=1,.visible=1,.loaded=1,.layer=i&7};
        PcScriptSprite s={.active=1,.visible=1,.single=type==1};
        PcMotionState *m=type ? &s.motion : &b.motion;
        m->id=(i&1)?Script_AllocMotionSlot(i):-1;
        CHECK(m->id==((i&1)?1:-1));
        m->active=(i>>1)&1;
        m->rest=99;
        if (i&4) {
            unsigned short *buf=Memory_AllocForGroup(512,4,0);
            CHECK(buf);
            if (type) s.palette=buf;
            else b.palette=buf;
        }
        if (type==2) {
            for (int j=0;j<24;j++)
                if (i&(1<<(j%8))) s.animations[j]=Memory_AllocForGroup(4+j,4,0);
            for (int j=0;j<2;j++)
                if (i&(8<<j)) s.files[j]=Memory_AllocForGroup(64+j,4,0);
        }
        if (!type) {
            unsigned char *reg=host_io+1+4096*(b.layer/4);
            *reg=255;
            CHECK(Script_UnloadBackground(&b)==1 && !b.active && !b.visible && !b.palette && b.loaded);
            CHECK(*reg==(255^(1<<(b.layer%4))));
        } else {
            CHECK((type==1?Script_UnloadSprite(&s):Script_UnloadAnimatedSprite(&s))==1);
            CHECK(!s.active && s.visible && !s.palette && !s.files[0] && !s.files[1]);
            for (int j=0;j<24;j++) CHECK(!s.animations[j]);
        }
        CHECK(m->id==-1 && m->rest==99 && m->active==((i&3)==2));
        CHECK(!Script_FreeMotionSlot(1) && duel_live_bytes(0)==start);
    }
    return 0;
}

/* EUR 029f74 and 02838c have the same two integer divisions per channel.
 * Use the one with a pointer parameter to retain the literal source. */
#define Obj Fade
#define Script_UploadSpritePalette capture_palette
#define Script_StepSpritePalette reference_fade
#include "../../src/main/Script_StepSpritePalette.c"
#undef Script_StepSpritePalette
#undef Script_UploadSpritePalette
#undef Obj
static int destination,bytes,calls;
static unsigned char capture[512];
int capture_palette(Fade *o, void *p, int d, int n) {
    (void)o;
    destination=d;
    bytes=n;
    ++calls;
    memcpy(capture,p,n);
    return 1;
}
extern int Script_DrawBackground(void *);
static int fade_tests(void) {
    GX_SetBankForBGExtPltt(16);
    GX_SetBankForOBJExtPltt(32);
    GX_SetBankForSubBGExtPltt(128);
    GX_SetBankForSubOBJExtPltt(256);
    int baseline=duel_live_bytes(0),runs=0;
    unsigned short src[256];
    for (int i=0;i<256;i++) src[i]=(unsigned short)(i*12431+111);
    for (int bg=0;bg<2;bg++) for (int layer=0;layer<(bg?8:2);layer++)
    for (int j=0;j<8;j++) for (int amount=-16;amount<=16;amount++)
    for (int duration=6;duration<=7;duration++) {
        int single=j&1,wide=(j>>1)&1,ext=(j>>2)&1;
        int sub=bg?layer>=4:layer;
        int slot=layer%4;
        int offset=ext?512:wide?0:64;
        if (bg && !single) { wide=1; offset=0; }
        unsigned char *region=host_palette+1024*sub+(bg?0:512);
        int size=512;
        if (ext) {
            region=bg?(sub?host_sub_bg_ext:host_main_bg_ext[0]):extended_obj[sub];
            size=bg?32768:8192;
        }
        PcScriptBg b={.layer=layer,.active=1,.animate=1,.loaded=single,
            .input={.colors=wide,.palette=single?offset:ext,.flags=single?ext:!ext},
            .target.palette_slot=slot,.palette=src,.duration=duration,.value=amount};
        PcScriptSprite s={.screen=sub,.single=single,.palette=src,.value=amount,.duration=duration,
            .image={.mode=single?wide:!wide,.palette=single?offset:96,.flags=single?ext:!ext},
            .set={.mode=single?!wide:wide,.palette=single?96:offset,.flags=single?!ext:ext}};
        Fade f={.kind1=wide,.kind2=wide,.dest1=offset,.dest2=offset,.buffer=src,
                .amount=amount,.duration=duration,.b2=single};
        for (int t=0;t<duration;t++) {
            calls=0;
            CHECK(reference_fade(&f)==1 && calls==1 && bytes==(wide?512:32) && destination==offset);
            int start=destination+(bg && single && ext ? slot*8192:0);
            unsigned char expected[32768];
            memset(region,0xa5,size);
            memset(expected,0xa5,size);
            memcpy(expected+start,capture,bytes);
            CHECK((bg?Script_DrawBackground(&b):Script_StepSpritePalette(&s))==1);
            CHECK(f.step==(bg?b.counter:s.counter) && !memcmp(expected,region,size));
            CHECK(duel_live_bytes(0)==baseline);
            runs++;
        }
    }
    printf("%d palette frames checked\n",runs);
    return 0;
}

static int scroll_bg(void) {
    unsigned char expected[8192];
    memcpy(expected,host_io,sizeof expected);
    for (int layer=-1;layer<=8;++layer) for (int i=-8192;i<8192;i++) {
        PcScriptBg b={.layer=layer,.active=(i&2)!=0,.animate=(i&1)!=0,
                      .position={.x=i,.y=-i*17}};
        if (b.active && (unsigned)layer<8) {
            unsigned x=-(b.position.x>>4),y=-(b.position.y>>4);
            unsigned value=(x&511)|((y<<16)&0x1ff0000);
            memcpy(expected+16+(layer>=4?4096:0)+4*(layer&3),&value,4);
        }
        CHECK(Script_DrawBackground(&b)==1 && !memcmp(expected,host_io,sizeof expected));
    }
    return 0;
}

/* EUR 0278dc, including the state kept across the descriptor reset. */
static int setup_bg(void) {
    const unsigned modes[]={0,1,2,3,5,6,7,8};
    const unsigned slots[]={2,3,2,3,2,3,2,3};
    const unsigned masks[]={16,32,64,96};
    int runs=0;
    for (int k=0;k<4;k++) {
        memset(host_io+0x244,0,3);
        GX_SetBankForBGExtPltt(masks[k]);
        for (int l=0;l<8;l++) for (int f=0;f<16;f++)
        for (int i=0;i<128;i++) {
            PcScriptBg obj={.layer=l,.priority=3,.animate=1,.busy=1,.duration=54};
            obj.state.values[i%32]=i+256;
            unsigned offset=(unsigned)(i%15)*16384+192;
            PcBgInput r={.size=i&3,.colors=(i>>2)&1,.offset=offset,.palette=i*32,
                         .position={.x=(i-64)*16+3,.y=(63-i)*16+1,.z=83},.flags=f};
            unsigned char *io=host_io+4096*(l>=4);
            unsigned short old=0xffff,ctrl;
            memcpy(io+8+2*(l%4),&old,2);
            io[1]=0xf0;
            CHECK(Script_ResetBackground(&obj,&r)==1);
            memcpy(&ctrl,io+8+2*(l%4),2);
            unsigned bank=(f&2)?i%15:0;
            unsigned slot=(l<2 && masks[k]==32)?(unsigned)l:slots[l];
            unsigned ext=(l%4<2 && slot>=2)?8192:0;
            CHECK(ctrl==64+16384*r.size+128*r.colors+512*(l%4)+4*(bank+1)+ext);
            CHECK(io[1]==(0xf0|(1<<(l%4))));
            CHECK(obj.layer==l && obj.active && obj.visible && obj.loaded && obj.motion.id==-1);
            CHECK(!obj.busy && !obj.priority && !obj.animate && !obj.duration && !obj.palette);
            CHECK(obj.state.values[i%32]==256+i && !memcmp(&obj.position,&r.position,sizeof r.position));
            CHECK(obj.target.mode==modes[l] && obj.target.palette_slot==slot);
            CHECK(obj.target.flag==(f&1) && obj.target.x==((i+64)%128) && obj.target.y==((191-i)%128));
            CHECK(obj.target.a==((f&4)?-1:(int)(offset-bank*16384)));
            CHECK(obj.target.b==((f&8)?-1:r.palette));
            runs++;
        }
    }
    memset(host_io+0x244,0,3);
    printf("%d background initializations\n",runs);
    return 0;
}

/* EUR 020242d4, 0202a718 and 0202abdc. */
#include "script_providers.h"
static int light_words(void) {
    PcLightScript light={0};
    for (unsigned i=0;i<65536;i++) {
        unsigned expected[4][2];
        for (unsigned j=0;j<4;j++) {
            PcLight *s=&light.slots[j];
            s->direction[0]=(short)(i+j);
            s->direction[1]=(short)(i*13+j);
            s->direction[2]=(short)(i*31-j);
            s->color=(unsigned short)(i*7+j);
            unsigned x=(unsigned)(s->direction[0]>>3);
            unsigned y=(unsigned)(s->direction[1]>>3);
            unsigned z=(unsigned)(s->direction[2]>>3);
            expected[j][0]=(x&1023)|((y<<22)>>12)|((z<<22)>>2)|(j<<30);
            expected[j][1]=s->color|(j<<30);
        }
        CHECK(Script_ApplyLights(&light)==1);
        CHECK(!memcmp(pc_lights,expected,sizeof expected));
        CHECK(!memcmp(host_io+0x4c8,expected[3],8));
    }
    puts("262144 tagged light directions and colors");
    return 0;
}
static void put_half(unsigned char *dst,int offset,unsigned short value) {
    memcpy(dst+offset,&value,2);
}
static unsigned short master(int value) {
    return value<0 ? 0x8000-value : value>0 ? 0x4000+value : 0;
}
static int screen_words(void) {
    unsigned char expected[8192],saved[8192];
    memcpy(saved,host_io,sizeof saved);
    const int edges[]={-17,-1,0,1,16,191,192,255,256,257};
    int checked=0;
    for (int i=0;i<10000;i++) for (int win=-1;win<=4;win++) {
        int a=edges[i%10],b=edges[i/10%10],c=edges[i/100%10],d=edges[i/1000];
        PcScreenScript o={.active=1,.mode=2,.window=win,
            .v1={.x=a*16+1,.y=b*16+2},.v2={.x=c*16+7,.y=d*16+15}};
        memset(expected,0xa5,sizeof expected);
        memcpy(host_io,expected,sizeof expected);
        int visible=(a>0 || c<256) && a<c && b<d;
        if ((unsigned)win<4) {
            int base=win>=2?4096:0,sel=win&1;
            put_half(expected,base+64+2*sel,(unsigned)a*256+(c&255));
            put_half(expected,base+68+2*sel,(unsigned)b*256+(d&255));
            if (visible) expected[base+1]|=32<<sel;
            else expected[base+1]&=~(32<<sel);
        }
        CHECK(Script_ApplyEffect(&o)==1 && o.visible==visible && !memcmp(expected,host_io,sizeof expected));
        checked++;
    }
    for (int i=-16;i<=16;i++) for (int j=-16;j<=16;j++) {
        PcScreenScript o={.active=1,.mode=1,.v0={.x=i*16+7,.y=j*16+1}};
        put_half(expected,108,master(i));
        put_half(expected,4096+108,master(j));
        CHECK(Script_ApplyEffect(&o)==1 && !memcmp(expected,host_io,sizeof expected));
        checked++;
    }
    for (int e=-1;e<=2;e++) for (int blend=0;blend<3;blend++)
    for (int i=0;i<4096;i++) {
        int top=i&63,bottom=i>>6,c=i%17,d=(i/17)%17,v=i%33-16;
        PcScreenScript o={.active=1,.mode=3,.engine=e,.blend=blend,.top=top,.bottom=bottom,
                          .v3={.x=c*16+7,.y=d*16+1,.z=v*16+2}};
        if ((unsigned)e<2 && blend<2) {
            int base=e*4096+80;
            put_half(expected,base,top+bottom*256+(blend?(v<0?192:128):64));
            put_half(expected,base+2,c+d*256);
            if (blend) put_half(expected,base+4,v<0?-v:v);
        }
        CHECK(Script_ApplyEffect(&o)==1 && !memcmp(expected,host_io,sizeof expected));
        checked++;
    }
    for (int mode=0;mode<=4;mode++) {
        PcScreenScript o={.active=mode==0 || mode==4,.mode=mode};
        CHECK(Script_ApplyEffect(&o)==1 && !memcmp(expected,host_io,sizeof expected));
        checked++;
    }
    memcpy(host_io,saved,sizeof saved);
    printf("%d screen draw updates\n",checked);
    return 0;
}
