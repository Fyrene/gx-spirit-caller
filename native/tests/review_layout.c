/* Write through the C types. Compare the entire backing stores against
 * independent EUR byte positions, including unmodified neighbours. */
#include "list_owner.h"
#include "game/scene2d.h"
#include "save/game_save.h"
#include "save/mail.h"
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#define WIDTH(T, field, n) _Static_assert(sizeof(((T*)0)->field)==(n),#field)
WIDTH(LegacyEvents, list_start, 4);
WIDTH(LegacyEvents, list_ring, 128*2);
WIDTH(LegacyEvents, entries, 48*24);
WIDTH(LegacyEvents, owner_handle, 4);
WIDTH(PcTrigger, target_slots, 10);
WIDTH(PcTrigger, value, 4);
WIDTH(Ov002Player, slots, 12*20);
WIDTH(Ov002Player, hand, 80*4);
WIDTH(Ov002Player, grave, 110*4);
WIDTH(Ov002Duel, replyValues, 16);
WIDTH(Save, cardCounts, 760);
WIDTH(Save, cardMarks, 1520);
WIDTH(Save, duelBonusSeenBits, 16);
WIDTH(PcMailbox, entries, 80*6);
_Static_assert(sizeof(Ov002Duel)==0x1dc0 && sizeof(Ov002Player)==0x868,"duel stride");

static void put(unsigned char *dst, unsigned value, int bytes) {
    for (int i=0;i<bytes;i++) dst[i]=(unsigned char)(value>>(8*i));
}
static int triggers(void) {
    LegacyEvents events;
    unsigned char bytes[sizeof events];
    memset(&events,0x55,sizeof events);
    memset(bytes,0x55,sizeof bytes);
    for (unsigned i=0;i<48;i++) {
        PcTrigger *t=&events.entries[i];
        unsigned char *p=bytes+i*24;
        t->id=4100+i;
        put(p,4100+i,2);
        t->side=i&1;
        t->slot=i%32;
        t->kind=i;
        t->mode=i%4;
        t->flag14=(i>>2)&1;
        t->disabled=(i>>3)&1;
        put(p+2,(i&1)|((i%32)<<1)|(i<<6)|((i%16)<<12),2);
        t->copy=511-i;
        t->flag2=i&1;
        put(p+4,0x11|((i&1)<<2)|((511-i)<<6),2);
        t->target_count=i;
        t->target_base=99-i;
        put(p+6,i|((99-i)<<8),2);
        for (int j=0;j<5;j++) {
            t->target_slots[j]=i*5+j;
            put(p+8+2*j,i*5+j,2);
        }
        t->extra=127-i;
        put(p+18,127-i,2);
        t->value=0x9abc0000+i;
        put(p+20,0x9abc0000+i,4);
        CHECK(!memcmp(&events,bytes,sizeof events));
    }
    /* 022ce720 aliases 022ce288 + 0x498. Check all wraps, including
     * upper index bits and the largest two-sided monster mask. */
    for (unsigned i=0;i<256;i++) {
        unsigned start=0xffffff00u+i;
        events.list_start=start;
        put(bytes+0x494,start,4);
        unsigned head=start&127;
        events.list_ring[head]=0;
        put(bytes+0x498+2*head,0,2);
        for (unsigned j=1;j<=10;j++) {
            events.list_ring[head]++;
            events.list_ring[(head+events.list_ring[head])&127]=i+j;
            put(bytes+0x498+2*head,j,2);
            put(bytes+(0x022ce720-0x022ce288)+2*((start+j)&127),i+j,2);
            CHECK(!memcmp(&events,bytes,sizeof events));
        }
    }
    events.first_result=7;
    put(bytes+0x5b4,7,4);
    events.owner_handle=0xaabbccdd;
    events.result=0x7d;
    events.target=1;
    put(bytes+0x48c,0xaabbccdd,4);
    put(bytes+0x5a8,0x7d,4);
    put(bytes+0x5ac,1,4);
    CHECK(!memcmp(&events,bytes,sizeof events));
    return 0;
}

static int duel_layout(void) {
    _Static_assert(offsetof(Ov002Duel,phase)==0x022d016c-0x022cf16c+0xcf8 &&
                   sizeof(((Ov002Duel*)0)->phase)==4, "EUR phase word");
    _Static_assert(sizeof(Ov002CardWord)==4, "selected reply stride");
    for (unsigned copy=0;copy<512;copy++) {
        Ov002CardWord card={.id=0x1316,.index=copy>>1,.player=copy&1};
        u32 value;
        memcpy(&value,&card,sizeof value);
        CHECK((value<<18>>31)+2*(value<<2>>24)==copy);
    }
    for(unsigned i=0;i<65536;i++) {
        unsigned short words[3]={(unsigned short)~i,i,i};
        u32 raw=0xabcd0000u|i;
        Ov002CardWord word;
        memcpy(&word,&raw,sizeof word);
        CHECK(word.player==((raw<<18)>>31));
        PcTrigger t={0};
        memcpy(&t, words, sizeof words);
        CHECK(t.id==words[0] && t.side==(i&1) && t.flag2==((i>>2)&1) && t.flag5==((i>>5)&1));
    }
    Ov002Duel d={0};
    unsigned char bytes[0x1dc0]={0};
    for (unsigned side=0;side<2;side++) {
        Ov002Player *p=&d.players[side];
        unsigned char *base=bytes+side*0x868;
        p->handCount=65+side;
        put(base+12,65+side,4);
        for (unsigned i=0;i<12;i++) {
            Ov002Slot *s=&p->slots[i];
            unsigned char *dest=base+0x30+20*i;
            s->card.id=4100+i;
            s->card.index=73+i;
            s->card.player=side;
            s->active=0x8900+i;
            s->chain=i+2;
            s->counter=0x89000000u+i+side;
            put(dest+12,0x89000000u+i+side,4);
            s->flags=0xf0000010+i;
            put(dest,(4100+i)|(side<<13)|((73+i)<<22),4);
            put(dest+8,0x8900+i,2);
            put(dest+10,i+2,2);
            put(dest+16,0xf0000010+i,4);
            CHECK(!memcmp(&d,bytes,sizeof d));
        }
        for (unsigned i=0;i<110;i++) {
            p->grave[i].id=4210+i+side;
            put(base+0x418+4*i,4210+i+side,4);
            if (i<80) {
                p->hand[i].id=4500+i+side;
                put(base+0x120+4*i,4500+i+side,4);
            }
            CHECK(!memcmp(&d,bytes,sizeof d));
        }
    }
#define WORD(field, off) do { \
    _Static_assert(_Generic(d.field,int:1,default:0) && sizeof d.field==4,#field); \
    d.field=-(off); put(bytes+(off),d.field,4); \
    CHECK(!memcmp(&d,bytes,sizeof d)); \
} while (0)
    WORD(turnPlayer,0x1cec);
    WORD(winner,0x1d00);
    WORD(duelKind,0x1d04);
    WORD(lethalCard,0x1d08);
    WORD(linked,0x1d0c);
    WORD(linkEnded,0x1d10);
    WORD(idle,0x1d14);
    WORD(duelStep,0x1d18);
    WORD(turnStep,0x1d1c);
    WORD(endAfterBattle,0x1d34);
    WORD(lastTurnState,0x1d38);
    WORD(recheckField,0x1d3c);
    WORD(recheckCount,0x1d40);
    WORD(dialogResult,0x1d44);
    WORD(selectionKind,0x1d48);
    WORD(selectionActive,0x1d4c);
    WORD(selectionDone,0x1d50);
    WORD(actionRunning,0x1d54);
    WORD(selectionCard,0x1d58);
    WORD(selectedId,0x1d5c);
    WORD(selectedCopy,0x1d60);
    WORD(selectedAction,0x1d64);
    WORD(actionState,0x1d68);
    WORD(selectionPlayer,0x1d6c);
    WORD(selectedPlayer,0x1d70);
    _Static_assert(_Generic(d.selectedArea,unsigned int:1,default:0) && sizeof d.selectedArea==4,"area");
    d.selectedArea=0xf0000012u;
    put(bytes+0x1d74,d.selectedArea,4);
    CHECK(!memcmp(&d,bytes,sizeof d));
    WORD(selectedIndex,0x1d78);
    WORD(actionSlot,0x1d7c);
    WORD(requestActive,0x1d90);
    WORD(requestPlayer,0x1d94);
    WORD(requestKind,0x1d98);
    WORD(requestState,0x1d9c);
#undef WORD
    for (unsigned i=0;i<8;i++) {
        d.requestValues[i]=0x1270+i;
        d.replyValues[i]=0x8910+i;
        put(bytes+0x1da0+2*i,0x1270+i,2);
        put(bytes+0x1db0+2*i,0x8910+i,2);
    }
    CHECK(!memcmp(&d,bytes,sizeof d));
    return 0;
}

static int save_layout(void) {
    unsigned char bytes[0x1b0c]={0}, actual[0x1b0c];
    pc_restore_snapshot(bytes);
    gSave.level=0x1234;
    put(bytes+0xa52,0x1234,2);
    for (unsigned i=0;i<760;i++)
        gSave.cardCounts[i]=bytes[0xc74+i]=(unsigned char)(i*13+1);
    for (unsigned i=0;i<1520;i++)
        gSave.cardMarks[i]=bytes[0xf6c+i]=(unsigned char)((760+i)*13+1);
    for (unsigned i=0;i<4;i++) {
        unsigned word=0;
        for (unsigned j=0;j<4;j++)
            word|=((2280+4*i+j)*13+1u) % 256u << (8*j);
        gSave.duelBonusSeenBits[i]=word;
        put(bytes+0x155c+4*i,word,4);
    }
    for (unsigned i=0;i<80;i++) {
        pc_mail.entries[i]=(PcMailEntry){i+1,100+i,500+i,0xa000+i};
        unsigned char *p=bytes+0x18c4+6*i;
        p[0]=i+1;
        p[1]=100+i;
        put(p+2,500+i,2);
        put(p+4,0xa000+i,2);
    }
    pc_mail.count=80;
    pc_mail.next=27;
    put(bytes+0x1aa4,80,2);
    put(bytes+0x1aa6,27,2);
    for (unsigned i=0;i<10;i++) {
        pc_quiz_history.questionsSeen[i]=0x10000000+i;
        pc_quiz_history.questionsSolved[i]=0x20000000+i;
        put(bytes+0x1ab8+4*i,0x10000000+i,4);
        put(bytes+0x1ae0+4*i,0x20000000+i,4);
    }
    pc_save_snapshot(actual);
    CHECK(!memcmp(bytes,actual,sizeof bytes));
    return 0;
}
extern int Ov002_HasPendingEffectForCopy(int);
extern int Ov002_DidOpponentTakeBattleDamage(void *, int);
extern int Ov002_IsReaperTargetingNode(Ov002Node *, void *);
extern int Ov002_RunVanitysCallRequest(int, int);

static int packed_decisions(void) {
    LegacyEvents *events=&gOv002_Chain;
    unsigned char expected[sizeof *events];
    for (unsigned n=0;n<=16;n++) {
        memset(events,0x50,sizeof *events);
        for (unsigned j=0;j<16;j++)
            events->entries[32+j].id=j%3==0 ? 0x12d3 : j%3==1 ? 0x147e : 0x1500+j;
        memcpy(expected,events,sizeof expected);
        for (unsigned j=2;j<n;j+=3)
            expected[(0x022ce588-0x022ce288)+24*j+4]|=14;
        CHECK(Ov002_RunVanitysCallRequest(n&1,n)==1);
        CHECK(!memcmp(expected,events,sizeof expected));
    }
    memset(events,0,sizeof *events);
    for (unsigned j=0;j<32;j++) events->entries[j].copy=511-j;
    for (int n=0;n<=32;n++) {
        events->primary_count=n;
        memcpy(expected,events,sizeof expected);
        put(expected+0x490,n,4);
        CHECK(!memcmp(expected,events,sizeof expected));
        for (int v=-1;v<=512;v++)
            CHECK(Ov002_HasPendingEffectForCopy(v)==(v<=511 && v>511-n));
    }
    for (unsigned i=0;i<65536;i++) {
        PcTrigger t={0};
        u16 half=i;
        memcpy((unsigned char *)&t+2,&half,2);
        for (unsigned b=0;b<2;b++) {
            u32 value=b ? 0xffffffffu : 0xffdfffffu;
            memcpy((unsigned char *)&t+20,&value,4);
            CHECK(Ov002_DidOpponentTakeBattleDamage(&t,17)==
                  (((i>>6)&63)==15 && (value<<10>>31)!=(i&1)));
            Ov002Node node={.pair=0x1598+b};
            memcpy((unsigned char *)&node+2,&half,2);
            unsigned k=i&15;
            CHECK(Ov002_IsReaperTargetingNode(&node,&t)==
                  ((k==2 && !b) || k==10 || k==11 || ((k==6 || k==7) && (i&16))));
        }
    }
    return 0;
}

int main(void) {
    CHECK(!packed_decisions());
    CHECK(!triggers() && !duel_layout() && !save_layout());
    puts("EUR layouts: 48 triggers, 24 slots, 160 hand, 220 grave, 6924-byte save");
    return 0;
}
