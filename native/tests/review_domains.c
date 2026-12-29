#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#define FN(addr) func_ov002_##addr
extern CardListFunction FN(02249090),FN(0224a3d0),FN(0224b49c),FN(0224c69c),FN(0224e8fc),FN(02253390);
typedef struct { int key, target, area; CardListFunction *fn; } Test;
#define T(k,t,a,f) {k,t,a,FN(f)}
static const Test cases[]={
 T(0x1232,0x1117,13,02249090),T(0x12de,0xfc9,13,02249090),
 T(0x1476,0x1121,11,0224a3d0),T(0x15d0,0x15d1,11,0224a3d0),
 T(0x15d4,0x15d5,11,0224a3d0),T(0x165b,0x1645,11,0224a3d0),
 T(0x16fd,0x16fd,11,0224a3d0),T(0x17dd,0xff8,11,0224a3d0),
 T(0x1821,0x1820,11,0224a3d0),T(0x189a,0xfa7,11,0224a3d0),
 T(0x1507,0x1508,12,0224b49c),T(0x1508,0x1507,12,0224b49c),
 T(0x1610,0x1377,13,0224c69c),T(0x1611,0xfc9,13,0224c69c),
 T(0x167d,0x167c,13,0224c69c),T(0x1713,0x16f8,13,0224c69c),
 T(0x195c,0x1951,13,0224c69c),T(0x19b1,0x19a9,13,0224c69c),
 T(0x183d,0x1782,14,0224e8fc),T(0x1a42,0xfe4,14,0224e8fc)
};
static int run(void){
    int trials=0;
    for(unsigned i=0;i<sizeof cases/sizeof *cases;i++){
        const Test *t=cases+i;
        int idx=Ov002_FindCardListHandlerIndex(t->key);
        CHECK(idx>=0 && gOv002_CardListHandlers[idx].function==t->fn);
        for(int p=0;p<2;p++)for(int yes=0;yes<2;yes++){
            Ov002Duel *d=&gOv002_Duel;
            memset(d,0,sizeof *d);
            Ov002Player *r=&d->players[p];
            Ov002CardWord *areas[]={r->hand,r->extra,r->deck,r->grave};
            u32 *counts[]={&r->handCount,&r->extraCount,&r->deckCount,&r->graveCount};
            *counts[t->area-11]=2;
            Ov002CardWord *row=areas[t->area-11];
            row[0].id=4507;
            row[1]=(Ov002CardWord){.id=yes?t->target:5418,.player=p,.index=1};
            d->records[2+p].id=row[1].id;
            gOv002_CardList.count=0;
            gOv002_CardListHandlers[idx].function(p,t->key,1);
            if(gOv002_CardList.count!=yes)fprintf(stderr,"key %x p%d yes%d got%d\n",t->key,p,yes,gOv002_CardList.count);
            CHECK(gOv002_CardList.count==yes);
            if(yes)CHECK(gOv002_CardListCards[0].id==t->target && gOv002_CardListAreas[0]==t->area);
            trials++;
        }
    }
    CHECK(gOv002_CardListHandlers[390].function==FN(02253390));
    for(int p=0;p<2;p++)for(int kind=12;kind<=15;kind++){
        Ov002Player *r=&gOv002_Duel.players[p];
        Ov002CardWord *areas[]={r->extra,r->deck,r->grave,r->removed};
        unsigned cap[]={30,80,110,110};
        u32 *counts[]={&r->extraCount,&r->deckCount,&r->graveCount,&r->removedCount};
        int j=kind-12;
        memset(r,0,sizeof *r);
        for(unsigned n=0;n<=cap[j];n++){
            *counts[j]=n;
            if(n)areas[j][n-1]=(Ov002CardWord){.id=4000+n,.index=n,.player=p};
            gOv002_CardList.count=0;
            gOv002_CardListHandlers[390].function(p,65535,kind);
            CHECK((unsigned)gOv002_CardList.count==n);
            CHECK(!memcmp(gOv002_CardListCards,areas[j],4*n));
            for(unsigned k=0;k<n;k++)CHECK(gOv002_CardListAreas[k]==kind);
            trials++;
        }
    }
    printf("%d list domain checks\n",trials);
    return 0;
}
#include "game/ov002_selection.h"
extern unsigned Card_GetType(int),Card_GetIcon(int);
extern int Ov002_HasSpellTrapSummonMaterials(int,int),Ov002_HasPairedSummonMaterials(int,int);
extern int Ov002_RunLastTurn(void);
static int selectors(const DuelCardTables *cards) {
    Ov002Duel *d=&gOv002_Duel;
    int spell=0;
    for(int i=1;i<1460 && !spell;i++){
        int id=cards->properties[i][0]&8191;
        if(Card_GetType(id)==22 && Card_GetIcon(id)==4) spell=id;
    }
    CHECK(spell && Card_GetType(0x1316)==23);
    for(int side=0;side<2;side++){
        Ov002Slot *slots=d->players[side].slots;
        const int picks[][3]={{0x19a3,0x1316,3},{0x19a4,spell,3},{0x19c8,0x1315,2}};
        for(int i=0;i<3;i++)for(int n=0;n<=4;n++){
            memset(d,0,sizeof *d);
            for(int j=0;j<n;j++){
                slots[5+j].card.id=picks[i][1];
                slots[5+j].active=1;
            }
            CHECK(Ov002_HasSpellTrapSummonMaterials(side,picks[i][0])==(n>=picks[i][2]));
            CHECK(gOv002_Selection.player==side && gOv002_Selection.card==picks[i][0]);
        }
        for(int k=0;k<4;k++)for(int i=0;i<4;i++){
            memset(d,0,sizeof *d);
            slots[0].card.id=0x18bf+i;
            slots[4].card.id=0x196b+k;
            slots[0].active=slots[4].active=1;
            CHECK(Ov002_HasPairedSummonMaterials(side,0x196b+k)==(i==k));
        }
        memset(d,0,sizeof *d);
        d->turnPlayer=side;
        d->phase=7;
        CHECK(!Ov002_RunLastTurn() && d->lastTurnState==1 && d->savedPhase==7);
        CHECK(!Ov002_RunLastTurn() && d->lastTurnState==8);
    }
    puts("30 material thresholds, 32 paired IDs and two empty Last Turn starts");
    return 0;
}
#include "command_queue.h"
#include "board_message.h"
extern BoardMessage gOv002_DuelEffects;
#include "list_owner.h"
#include "links/trigger_actions.h"
extern PcCommandQueue gOv002_CommandQueue;
extern int gOv002_PlayerTypes[];
extern int Ov002_ShuffleClosedHand(int),Ov002_QueueHalfLifeGainFrom14C0Node(Ov002Node *,void *);
extern int Ov002_RunSelectedSpecialSummon(void);
extern void Ov002_CommandSendScreen21(void);
_Static_assert(offsetof(PcCommandQueue,current.kind)==2 && offsetof(PcCommandQueue,current.id)==4 &&
               offsetof(PcCommandQueue,active)==0x80c && offsetof(PcCommandQueue,next)==0x810,"EUR command");
_Static_assert(offsetof(LegacyEvents,second_result)==0x5b8 && offsetof(Ov002Selection,list)==16,"EUR selection");

static int shuffled_words(void) {
    Ov002Duel *d=&gOv002_Duel;
    for(int p=0;p<2;p++)for(int n=0;n<=80;n++)for(int open=0;open<2;open++){
        memset(d,0,sizeof *d);
        Ov002Player *r=&d->players[p];
        r->handCount=n;
        unsigned char *bytes=(unsigned char *)r;
        bytes[0x11c]=open<<1;
        for(int i=0;i<80;i++) r->hand[i]=(Ov002CardWord){.id=4200+i,.player=i&1,.index=80-i,.unk17=i&1};
        u32 seed=0x456789abu+31*n+p;
        d->randomSeed=seed;
        Ov002Duel expected=*d;
        u32 words[80];
        memcpy(words,bytes+0x120,sizeof words);
        if(!open)for(int i=n-1;i>0;i--){
            seed=seed*0x343fdu+0x269ec3u;
            int pick=(((seed>>16)&32767)*(i+1))>>15;
            u32 tmp=words[pick]; words[pick]=words[i]; words[i]=tmp;
        }
        memcpy(expected.players[p].hand,words,sizeof words);
        memcpy(&expected.randomSeed,&seed,sizeof seed);
        CHECK(Ov002_ShuffleClosedHand(p)==(!open && n>0));
        CHECK(!memcmp(d,&expected,sizeof expected));
    }
    puts("324 complete duel states after hand shuffle");
    return 0;
}
static int commands(void) {
    Ov002Duel *d=&gOv002_Duel;
    PcCommandQueue *q=&gOv002_CommandQueue;
    Ov002Selection *s=&gOv002_Selection;
    for(int side=0;side<2;side++){
        memset(d,0,sizeof *d);
        for(int kind=0;kind<=17;kind++)if(kind<12||kind>=16){
            *q=(PcCommandQueue){.current={.number=side<<15,.kind=kind,.id=17},.active=1};
            Ov002_CommandSendScreen21();
            CHECK(!q->active && !q->next);
        }
        for(int variant=0;variant<2;variant++){
            Ov002Player *r=&d->players[side];
            r->graveCount=2;
            r->grave[0]=(Ov002CardWord){.id=0x1316,.index=5,.player=side,.unk17=1};
            r->grave[1]=(Ov002CardWord){.id=0x1570+variant,.index=8,.player=1,.unk17=1};
            d->records[17].id=r->grave[1].id;
            Ov002Duel expected=*d;
            unsigned char *grave=(unsigned char *)&expected+side*0x868+0x418+4;
            if(variant)grave[2]&=~2u;
            *q=(PcCommandQueue){.current={.number=side<<15,.kind=14,.id=17},.active=1};
            Ov002_CommandSendScreen21();
            CHECK(q->active && q->next==1 && !memcmp(d,&expected,sizeof expected));
            CHECK(gOv002_DuelEffects.mode==8 && gOv002_DuelEffects.selected.slot==14);
            CHECK(gOv002_DuelEffects.selected.index==1 && gOv002_DuelEffects.selected.side==(unsigned)side);
            Ov002_CommandSendScreen21();
            CHECK(q->active);
            gOv002_DuelEffects.mode=0;
            Ov002_CommandSendScreen21();
            CHECK(!q->active);
        }
        PcTrigger t={.side=side};
        for(int key=0;key<=1;key++)for(int sub=0;sub<16;sub++)for(int i=0;i<=4;i++){
            u16 values[]={0,1,2,1235,65535};
            Ov002Node node={.pair=0x14bf+key,.unk2=sub,.value=values[i]};
            gOv002_Chain=(LegacyEvents){0};
            *q=(PcCommandQueue){0};
            CHECK(!Ov002_QueueHalfLifeGainFrom14C0Node(&node,&t));
            int gain=key && !sub ? values[i]/2 : 0;
            CHECK(q->count==(unsigned)(gain!=0));
            if(gain)CHECK(q->entries[0].number==(0x24|(side<<15)) && q->entries[0].kind==gain);
        }
        memset(d,0,sizeof *d);
        *q=(PcCommandQueue){0};
        gOv002_Chain=(LegacyEvents){.second_result=1};
        CHECK(!Ov002_ChoosePlayerFieldTarget(&t,NULL) && !gOv002_Chain.second_result);
        gOv002_Chain.second_result=1;
        d->selectionDone=1;
        d->selectedAction=11;
        d->selectedPlayer=side;
        d->selectedArea=1;
        d->selectedIndex=2;
        d->players[side].slots[3].card=(Ov002CardWord){.id=0x1316,.index=7,.player=side};
        CHECK(Ov002_ChoosePlayerFieldTarget(&t,NULL)==1 && t.target_count==1);
        CHECK(t.target_slots[0]==(side|6|((14+side)<<5)));
        gOv002_PlayerTypes[side]=1;
        d->phase=3;
        d->players[side].slots[11].chain=1;
        d->nodes[1]=(Ov002Node){.pair=0x1669};
        *s=(Ov002Selection){.player=side,.card=0x196b,.mode=2,.count=2,.list={0x100,0x200},.part1=7};
        Ov002Selection expected=*s;
        expected.phase=1;
        CHECK(!Ov002_RunSelectedSpecialSummon() && d->dialogResult==1 && !memcmp(s,&expected,sizeof expected));
    }
    puts("28 command exits, four grave messages, 320 life gain nodes, two target confirmations and AI posture starts");
    return 0;
}
#include "battle/ai.h"
#include "ai/tests.h"
extern int FN(02281760)(void *,int,int);
extern int FN(0228c3d4)(int,int);
extern int FN(021fbf74)(int,int,int,PcAiCard *);
extern int Ov002_CountMonsters(int);
_Static_assert(sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,slots)==0x30 &&
               offsetof(Ov002Player,slots[5])==0x94 && sizeof(Ov002Slot)==20 &&
               offsetof(Ov002Slot,active)==8 && offsetof(Ov002Slot,flags)==16,
               "EUR AI rows");

static int ai_rows(void){
    Ov002Duel *d=&gOv002_Duel;
    static Ov002Duel before,after;
    int accepted=0;
    for(int p=0;p<2;p++){
        unsigned char *base=(unsigned char*)d+p*0x868;
        PcAiCard q={.id=0xfa6,.side=p,.mode=1};
        CHECK(q.location==(0x1000|p));
        for(unsigned present=0;present<32;present++)
        for(unsigned visible=0;visible<32;visible++)
        for(unsigned active=0;active<32;active++){
            memset(d,0,sizeof *d);
            for(int i=0;i<5;i++){
                unsigned bit=1u<<i;
                u32 word=(present&bit?0x1466u:0u)|(i<<17);
                u16 face=active&bit?0x8001:0;
                u32 flags=visible&bit?0x300u:0x200u;
                memcpy(base+0x30+i*20,&word,sizeof word);
                memcpy(base+0x38+i*20,&face,sizeof face);
                memcpy(base+0x40+i*20,&flags,sizeof flags);
            }
            CHECK(Ov002_CountMonsters(p)==__builtin_popcount(present));
            CHECK(!test_Ov002_AiUsesObeliskTheTormentor(&q,NULL));
            CHECK(test_Ov002_AiUsesShiftingShadows(&q,NULL)==!!(present&visible&~active));
            if(present==31 && !active){
                for(int mode=0;mode<2;mode++)
                    CHECK(FN(02281760)(&q,p,mode)==__builtin_popcount(visible));
            }
        }
        memset(d,0,sizeof *d);
        q.mode=0;
        CHECK(test_Ov002_AiUsesShiftingShadows(&q,NULL)==1);
        for(int live=0;live<2;live++)
        for(int grave=0;grave<2;grave++)
        for(int i=5;i<10;i++)for(int face=0;face<2;face++){
            memset(d,0,sizeof *d);
            d->phase=2;
            d->turnPlayer=p;
            d->players[p].lifePoints=live?8000:0;
            d->players[p].graveCount=grave;
            if(grave){
                d->players[p].grave[0]=(Ov002CardWord){.id=0xfa6,.player=p,.index=1};
                d->records[2+p].id=0xfa6;
            }
            d->players[p].slots[i].card=(Ov002CardWord){.id=0x137d,.player=p,.index=2};
            d->records[4+p].id=0x137d;
            d->players[p].slots[i].active=face;
            CHECK(!FN(0228c3d4)(1-p,0x137d) && !FN(0228c3d4)(p,0x1316));
            before=*d;
            int direct=!!FN(021fbf74)(p,p,i,NULL);
            after=*d;
            *d=before;
            CHECK(FN(0228c3d4)(p,0x137d)==direct && !memcmp(d,&after,sizeof after));
            CHECK(direct==(live && grave && !face));
            accepted+=direct;
        }
    }
    printf("AI: 65536 field masks, 128 fit scans, 80 back row calls (%d accepted)\n",accepted);
    return 0;
}

extern int FN(0226d00c)(int,int);

static int choices(void){
    Ov002Duel *d=&gOv002_Duel;
    memset(d,0,sizeof *d);
    d->requestState=2;
    gOv002_CardList.count=255;
    for(unsigned i=0;i<256;i++){
        /* Set high bits and alternate all non-ID flags. */
        u32 word=(4000+i) | ((i&1)<<13) | (0xffu<<14) | ((255-i)<<22) | (3u<<30);
        memcpy(gOv002_CardListCards+i,&word,4);
        gOv002_CardListAreas[i]=(u16)(((255-i)<<8)|14);
        gOv002_CardList.index=i;
        CHECK(FN(0226d00c)(i&1,0x132f)==1);
        CHECK((unsigned)d->replyValues[0]==4000+i);
        CHECK((unsigned)d->replyValues[1]==2*(255-i)+(i&1));
    }
    const int keys[]={0x14ee,0x15dd,0x1712,0x198e};
    for(int i=0;i<4;i++)for(int n=-1;n<=9;n++){
        d->dialogResult=n;
        memset(d->replyValues,0x55,sizeof d->replyValues);
        int expected=(unsigned)n>7?7:n;
        CHECK(FN(0226d00c)(i&1,keys[i])==1 && d->replyValues[0]==expected);
        for(int j=1;j<=7;j++)
            CHECK(d->replyValues[j]==(j<=expected ? 2*j+((255-j)&1) : 0x5555));
    }
    puts("256 chosen card words and 44 reversed multi-selection replies");
    return 0;
}

extern int pc_call_Ov002_ResolveRevealAndTestForDestruction(PcTrigger *);
extern int pc_call_Ov002_ResolveVirusDestruction(PcTrigger *);
extern int pc_call_Ov002_ResolveRecheckLifePointEffect(PcTrigger *,PcTrigger *);
extern int pc_call_Ov002_ResolveSpiritReturnOrEffect(PcTrigger *,PcTrigger *);
extern int pc_call_Ov002_ChooseFieldTarget(PcTrigger *,PcTrigger *);
_Static_assert(offsetof(LegacyEvents,result)==0x5a8,"EUR resolver step");

static int link_records(void){
    Ov002Duel *d=&gOv002_Duel;
    PcCommandQueue *q=&gOv002_CommandQueue;
    PcTrigger prev={.id=0x1316};
    for(int p=0;p<2;p++){
        for(int rev=0;rev<2;rev++)for(int ai=0;ai<2;ai++)for(int link=0;link<2;link++){
            memset(d,0,sizeof *d);
            gOv002_Chain=(LegacyEvents){.second_result=1};
            gOv002_PlayerTypes[p^rev]=ai;
            gOv002_PlayerTypes[1^(p^rev)]=!ai;
            PcTrigger t={.id=0xffa,.side=p,.flag14=rev,.mode=1};
            CHECK(pc_call_Ov002_ChooseFieldTarget(&t,link?&prev:NULL)==ai);
            CHECK(gOv002_Chain.second_result==ai && !t.target_count);
        }
        gOv002_PlayerTypes[p]=0;
        for(int h=0;h<2;h++)for(int j=0;j<2;j++){
            memset(d,0,sizeof *d);
            gOv002_Chain=(LegacyEvents){.result=0x7c};
            PcTrigger t={.id=j?0x188c:0x123b,.side=p};
            d->players[1-p].handCount=h;
            d->players[1-p].hand[0].id=0xfa6;
            CHECK(pc_call_Ov002_ResolveVirusDestruction(&t)==(h?0x7b:0));
            if(h) CHECK(d->selectionKind==7 && d->selectionFilter==0x02213654);
        }
        for(int i=0;i<10;i++)for(int face=0;face<2;face++){
            memset(d,0,sizeof *d);
            gOv002_Chain=(LegacyEvents){0};
            *q=(PcCommandQueue){0};
            Ov002Slot *slot=&d->players[p].slots[i];
            slot->card=(Ov002CardWord){.id=0xfa6,.index=4,.player=p};
            slot->active=face;
            slot->flags=4; /* Protected, including during temporary reveal. */
            PcTrigger t={.id=0xffa,.side=1-p,.mode=1,.target_count=1};
            t.target_slots[0]=p|(i<<1)|((8+p)<<5);
            CHECK(!pc_call_Ov002_ResolveRevealAndTestForDestruction(&t));
            CHECK(slot->active==face && slot->card.id==0xfa6);
            CHECK(q->count==(face?0u:4u));
            if(!face){
                PcCommand expected[]={{0x35|(p<<15),i,1,8},{43|(p<<15),0xfa6,1,0},
                                      {10,30,0,0},{0x35|(p<<15),i,0,8}};
                CHECK(!memcmp(q->entries,expected,sizeof expected));
            }
            PcTrigger stale={.id=0x1450,.side=p,.slot=i,.index=10+p};
            Ov002Duel snapshot=*d;
            CHECK(!pc_call_Ov002_ResolveRecheckLifePointEffect(&stale,face?&prev:NULL));
            stale.id=0x14fd;
            stale.mode=1;
            stale.kind=5;
            CHECK(!pc_call_Ov002_ResolveSpiritReturnOrEffect(&stale,face?&prev:NULL));
            CHECK(!memcmp(&snapshot,d,sizeof snapshot));
        }
    }
    puts("16 choice routes, 8 hand gates, 40 protected targets and 80 stale links");
    return 0;
}

#include "trial/summon.h"
#include "trial/fusion.h"
struct Ov002Self;
extern int FN(02216004)(struct Ov002Self *,u16 *);
extern int FN(0227b9b8)(int,int,int,int);
extern int FN(0227d8c4)(int,int,int);
extern int FN(0228c460)(int);
extern int FN(021bd45c)(int,int);
_Static_assert(offsetof(Ov002Player,grave)==0x418 && offsetof(Ov002Player,graveCount)==20 &&
    offsetof(Ov002Duel,phase)==0x1cf8 && offsetof(Ov002Slot,counter)==12 &&
    offsetof(Ov002Slot,value)==6 && sizeof(Ov002CardStats)==44 &&
    offsetof(Ov002CardStats,attack)==20 && offsetof(Ov002CardStats,defense)==24 &&
    offsetof(PcFusionWork,count)==8 && offsetof(PcFusionWork,value)==12,"EUR trial fields");

static int trial_rows(void){
    Ov002Duel *d=&gOv002_Duel;
    int keys[]={0x13a7,0x1ae5,0x1836},cuts[]={2001,3000,4000};
    for(int p=0;p<2;p++){
        memset(d,0,sizeof *d);
        d->turnPlayer=p;
        d->turnCount=1;
        d->phase=2;
        Ov002Player *own=&d->players[p],*other=&d->players[1-p];
        other->lifePoints=8000;
        for(int k=0;k<3;k++)for(int n=-1;n<=1;n++){
            own->lifePoints=cuts[k]+n;
            CHECK((FN(0227b9b8)(p,keys[k],0,0)==0)==(n>=0));
        }
        for(unsigned n=0;n<=110;n++){
            own->graveCount=n;
            if(n)own->grave[n-1].id=n%2?0x1537:4007;
            for(int icon=-1;icon<8;icon++){
                unsigned expected=(unsigned)icon==Card_GetIcon(0x1537)?(n+1)/2:0;
                CHECK((unsigned)FN(021bd45c)(p,icon)==expected);
            }
        }
        own->graveCount=0;
        for(int i=0;i<5;i++){
            Ov002Slot *slot=&other->slots[i];
            *slot=(Ov002Slot){.active=1,.card={.id=4007,.player=1-p}};
            PcTrigger hammer={.id=0x17f2,.side=p};
            u16 out=0xffff;
            CHECK(FN(02216004)((void*)&hammer,&out)==3000 && out==((1-p)|(i<<8)));
            own->lifePoints=3000;
            CHECK(FN(0228c460)(p)==1);
            own->lifePoints=3001;
            CHECK(!FN(0228c460)(p));
            slot->value=1;
            own->lifePoints=1;
            CHECK(!FN(0228c460)(p));
            *slot=(Ov002Slot){0};
        }
        for(int i=0;i<5;i++)own->slots[i]=(Ov002Slot){.active=1,.card={.id=4009,.player=p}};
        Ov002Player saved[2];
        memcpy(saved,d->players,sizeof saved);
        Ov002CardStats stats={.flags=0xdead,.mask28=0x1234};
        FN(02286110)(p,4007,0,NULL,&stats);
        CHECK(!memcmp(saved,d->players,sizeof saved));
        CHECK(stats.id==4007 && stats.attack==3000 && stats.defense==2500);
        CHECK(stats.flags==0xdead && stats.mask28==0x1234);
        d->records[p].id=0x1386;
        CHECK(FN(0227d8c4)(p,p,1)==3);
    }
    puts("AI trials: 18 LP boundaries, 1998 grave counts, 10 Hammer Shot and 30 threat scans, two full fields");
    return 0;
}

_Static_assert(offsetof(Ov002Duel,records)==0x10e4 && sizeof(Ov002CardRecord)==4 &&
               offsetof(Ov002Duel,flags)==0x10d0 && offsetof(Ov002Duel,turnPlayer)==0x1cec &&
               offsetof(Ov002Duel,battleStep)==0x1d2c,"EUR records and battle steps");
static int material_rows(void){
    Ov002Duel *d=&gOv002_Duel;
    const int ids[]={0x18a6,0x18a7,0x18a8,0x18f9};
    CHECK((uintptr_t)&pc_fusion_work==(uintptr_t)&gOv002_Chain+0x69c);
    CHECK((uintptr_t)gOv002_FusionMaterials==(uintptr_t)&gOv002_Chain+0x6b4);
    for(unsigned start=0;start<256;start++){
        int entries[4];
        memset(d,0,sizeof *d);
        for(unsigned j=0;j<4;j++){
            unsigned copy=(start+j*63)&255;
            u32 raw=0xc03fc000u | ((copy>>1)<<22) | ((copy&1)<<13) | 4007;
            memcpy(entries+j,&raw,4);
            d->records[copy].id=ids[j];
        }
        CHECK(FN(0223bcb4)(0x19ef,4,entries)==1);
        CHECK(pc_fusion_work.id==0x19ef && pc_fusion_work.count==4);
        for(unsigned j=0;j<4;j++){
            unsigned copy=(start+j*63)&255;
            d->records[copy].id=4007;
            CHECK(FN(0223bcb4)(0x19ef,4,entries)==0);
            d->records[copy].id=ids[j];
        }
    }
    for(int p=0;p<2;p++)for(int i=0;i<5;i++)for(int step=8;step<=9;step++){
        memset(d,0,sizeof *d);
        gOv002_CommandQueue=(PcCommandQueue){0};
        gOv002_Chain=(LegacyEvents){0};
        d->turnPlayer=1-p;
        d->flags=1;
        d->battleStep=step;
        d->players[p].slots[i]=(Ov002Slot){.card={.id=0x1596,.player=p},.active=1,.chain=4};
        d->nodes[4]=(Ov002Node){.kind=2,.pair=0x1598};
        CHECK(FN(022561e0)()==(step==9));
    }
    puts("1280 fusion material cases and 20 battle step checks");
    return 0;
}

#include "battle/target.h"
#include "pick/target.h"
#include "menu/reply_value.h"
extern int Ov002_FilterAttackTarget(int,int,int), Ov002_FilterAttackTribute(int,int,int);
_Static_assert(offsetof(PcCommandQueue,current.number)==0 && offsetof(PcCommandQueue,current.flags)==6 &&
               offsetof(PcListState,index)==8 && offsetof(Ov002Player,lifePoints)==0 &&
               offsetof(Ov002Player,handCount)==12 && offsetof(Ov002Player,hand)==0x120 &&
               sizeof(Ov002CardWord)==4 && offsetof(Ov002Duel,replyValues[1])==0x1db2,
               "EUR command, hand and reply");
static int selected_side, selected_index, visits;
static int accept_one(int side,int area,int index) {
    if (side!=selected_side || area!=11 || index!=visits) visits=-1000;
    visits++;
    return index==selected_index;
}
static int attack_views(void) {
    Ov002Duel *d=&gOv002_Duel;
    CHECK(pc_battle_target_filter(7,0x0225b2e8)==Ov002_FilterAttackTarget);
    CHECK(pc_battle_target_filter(9,0x0225b2e8)==Ov002_FilterAttackTarget);
    CHECK(pc_battle_target_filter(7,0x0225bcf4)==Ov002_FilterAttackTribute);
    memset(d,0,sizeof(*d));
    for(unsigned i=0;i<8;i++) d->replyValues[i]=0x9000+i;
    CHECK(FN(0226b3f0)()==0x9001);
    for(selected_side=0;selected_side<2;selected_side++){
        Ov002Player *r=&d->players[selected_side];
        for(unsigned i=0;i<80;i++) r->hand[i].id=(i&1)?0x1117:0x12de;
        for(selected_index=-1;selected_index<80;selected_index++){
            r->handCount=selected_index+1;
            visits=0;
            CHECK(FN(0228c9bc)(selected_side,accept_one,1,1)==selected_index);
            CHECK(visits==selected_index+1);
        }
        r->handCount=0;
    }
    puts("3 attack bindings, reply and 162 hand scans");
    return 0;
}

static int own_monsters(int side,int area,int index) {
    return side==selected_side && (area==selected_index || area==(selected_index+1)%5) && !index;
}
static int score_dispatch(void) {
    Ov002Duel *d=&gOv002_Duel;
    for(selected_side=0;selected_side<2;selected_side++)
    for(int best=0;best<5;best++) for(unsigned seed=1;seed<=32;seed++){
        memset(d,0,sizeof *d);
        d->randomSeed=seed;
        Ov002Player *r=&d->players[selected_side];
        selected_index=best;
        int other=(best+1)%5;
        r->slots[best].card=(Ov002CardWord){.id=4507,.player=selected_side,.index=best};
        r->slots[other].card=(Ov002CardWord){.id=4007,.player=selected_side,.index=other};
        r->deckCount=3;
        for(int i=0;i<3;i++)
            r->deck[i]=(Ov002CardWord){.id=i==0?4007:4507,.player=selected_side,.index=i+5};
        /* EUR AddToCardList saturates the shared cursor even for a count-only call. */
        for(int count=253;count<=255;count++){
            gOv002_CardList.count=count;
            CHECK(FN(0228de34)(selected_side,best)==255-count);
            CHECK(FN(0228de34)(selected_side,other)==(count<255));
            CHECK(gOv002_CardList.count==count);
        }
        gOv002_CardList=(PcListState){0};
        CHECK(FN(0228de34)(selected_side,best)==2 && FN(0228de34)(selected_side,other)==1);
        Ov002_AiPickTarget(selected_side,0x198e,own_monsters);
        CHECK(d->selectionDone && d->selectedAction==11 && d->selectedPlayer==selected_side);
        CHECK(d->selectedArea==(unsigned)best && d->selectedId==4507 &&
              d->selectedCopy==2*best+selected_side);
    }
    puts("320 score callback selections");
    return 0;
}

#include "fits/fits.h"
extern int FN(02270184)(int,int,int);
extern int Card_GetCardNeededForSummon(int);
static int tribute_views(void) {
    Ov002Duel *d=&gOv002_Duel;
    for(int p=0;p<2;p++) for(int m=0;m<5;m++){
        memset(d,0,sizeof *d);
        for(int k=0;k<3;k++){
            u16 card[16]={0x1708,(0x23<<6)|p,0,0,0,k==0?0x1706:k==1?0x1709:0x1708};
            PcFit *fn=k==0?fit_func_ov002_021e99a4:k==1?fit_func_ov002_021eb964:fit_func_ov002_021ea390;
            CHECK(fn(card,p,m)==(k==2));
            CHECK(fit_func_ov002_021efd38(card,p,m)==(k==2));
        }
        Ov002Slot *row=d->players[p].slots;
        row[m].card.id=4507;
        for(int id=0x164a;id<=0x164f;id++) for(int j=5;j<10;j++){
            gOv002_Selection=(Ov002Selection){.player=p,.active=1,.card=id};
            row[j].card.id=Card_GetCardNeededForSummon(id);
            CHECK(row[j].card.id && !FN(02270184)(p,0,m));
            row[j].active=1;
            CHECK(FN(02270184)(p,0,m)==0x800);
            row[j]=(Ov002Slot){0};
        }
    }
    puts("30 fit exits and 600 tribute scans");
    return 0;
}

int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!run());
    CHECK(!selectors(&cards));
    CHECK(!shuffled_words() && !commands());
    CHECK(!ai_rows() && !choices() && !link_records() && !trial_rows() && !material_rows());
    CHECK(!attack_views() && !score_dispatch() && !tribute_views());
    CardData_Free();
}
