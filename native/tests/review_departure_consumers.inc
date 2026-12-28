#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "list_owner.h"
#include "duel_commands.h"
#define D data_ov002_022cf16c
#define E data_ov002_022ce288
#define Q E.reactions
extern int func_ov002_021e71a4(void);
extern int data_ov002_022cd73c[];
static int battle;
static char labels[300][8];
static const char *label(int id){assert((unsigned)id<300);return labels[id];}
static void put(void *out,int id){strcpy(out,label(id));}
static void append(void *out,int id){strcat(out,id==999?"\n":label(id));}
/* PROMPTS */
static void messages(void){
    int n=0;
    for(int id=0;id<300;id++)snprintf(labels[id],8,"L%d",id);
    int tags[]={8,9,11,28};
    for(int j=0;j<4;j++)for(int p=0;p<2;p++)for(int local=0;local<2;local++){
        unsigned shift=j==3?16:18;
        unsigned low=j==3?0xe000u|(p<<9)|(p<<11)|33u:33u|(p<<9)|(3u<<10)|(j==0?0:0x4000);
        char baseline[256]={0};
        D.turnPlayer=p;data_ov002_022cd73c[1]=local;
        for(unsigned hi=0;hi<(1u<<(32-shift));hi++){
            unsigned word=low|(hi<<shift);
            Q=(PcReactions){0};
            func_ov002_02244fe4(tags[j],word);
            assert(Q.count==1 && Q.kind[0]==tags[j] && Q.value[0]==word);
            _Alignas(2) char eur[256]={0};
            eur_prompt((u16 *)eur);
            if(!hi)strcpy(baseline,eur);
            char got[256]={0};
            assert(native_prompt(got,&Q,local,p,battle,1));
            assert(!strcmp(got,eur) && !strcmp(got,baseline));
            n++;
        }
    }
    assert(n==458752);
    printf("departure messages %d equal\n",n);
}
#include "fits/fits.h"
static void listeners(void){
    int n=0,tags[]={8,9,11};
    for(int p=0;p<2;p++)for(int j=0;j<3;j++)for(int flipped=0;flipped<2;flipped++){
        memset(&D,0,sizeof D);
        memset(&E,0,sizeof E);
        PcTrigger shadow={.id=0x140f,.side=1-p},trap={.id=0x192e,.side=1-p};
        D.players[p].slots[3].card.id=0xfa7;
        D.players[p].slots[3].value=flipped;
        D.players[1-p].slots[2].card.id=0xfa7;
        for(unsigned hi=0;hi<16384;hi++){
            unsigned word=(hi<<18)|(flipped<<14)|(3u<<10)|(p<<9)|33;
            func_ov002_02244fe4(tags[j],word);
            assert(Q.count==1 && Q.value[0]==word && Q.kind[0]==tags[j]);
            assert(fit_Ov002_FitsSlotShadowOfEyes(&shadow,p,3)==(flipped && j<2));
            assert(fit_Ov002_FitsSlotDDTrapHole(&trap,p,3)==(flipped && j<2));
            n++;
        }
    }
    assert(n==196608);
    printf("departure listener pairs %d equal\n",n);
}
#include "command_queue.h"
#include "links/dispatch.h"
extern PcCommandQueue data_ov002_022ce950;
#define CMD data_ov002_022ce950
static int prompt;
extern int func_ov002_021fdc08(PcTrigger *);
void func_ov002_021ae400(int side,int msg){prompt=msg*2+side;}
static void resolutions(const unsigned *ids,unsigned count){
    int n=0;
    for(unsigned i=0;i<count;i++)for(int p=0;p<2;p++)
    for(int matched=0;matched<=(ids[i]==0x13e3);matched++){
        int id=ids[i],key=2+p;
        unsigned low=0xe000u|(p<<9)|((1-p)<<11)|key;
        static Ov002Duel baseline;
        static LegacyEvents events;
        static PcCommandQueue queue;
        int expected[10]={0};
        for(unsigned hi=0;hi<=65535;hi++){
            memset(&D,0,sizeof D);
            memset(&E,0,sizeof E);
            memset(&CMD,0,sizeof CMD);
            prompt=0;
            D.turnPlayer=p;
            D.players[0].lifePoints=D.players[1].lifePoints=8000;
            D.players[p].graveCount=1;
            D.players[p].grave[0]=(Ov002CardWord){.id=id,.index=1,.player=p};
            D.records[key].id=id;
            D.players[p].slots[0]=(Ov002Slot){.card={.id=0xfa7,.index=2,.player=p},.active=1};
            D.records[4+p].id=0xfa7;
            E.secondary_count=1;
            E.depth=1;
            PcTrigger *r=E.entries+32;
            *r=(PcTrigger){.id=id,.side=p,.slot=14,.mode=2,.index=key,.kind=28,.value=(hi<<16)|low};
            PcTrigger *old=pc_swap_list_owner(r);
            if(matched){Q.count=1;Q.kind[0]=28;Q.value[0]=low;}
            int highlight=pc_chain_highlight(r);
            assert(func_ov002_021fdc08(r)==!matched);
            if(matched){E.first_result=1;D.dialogResult=1;}
            int start=pc_chain_dispatch(r,NULL,0);
            assert(start==((id==0x17c5 || (id==0x13e3 && !matched))?-1:1));
            /* Probe resolution independently of any intermediate selection. */
            if(id==0x13e3){
                r->target_count=1;
                r->target_slots[0]=((4+p)<<5)|p;
            }
            E.result=0x80;
            int first=pc_resolve_effect(r,NULL),result=first;
            int returns[6]={0};
            for(int j=0;result && j<6;j++){
                E.result=result;
                returns[j]=result=pc_resolve_effect(r,NULL);
            }
            assert(!result && CMD.count>0);
            assert(first==((id==0x106d || id==0x19fe)?0x7f:id==0x17c5?0x78:0));
            pc_swap_list_owner(old);
            assert(r->value==((hi<<16)|low));
            r->value=low;
            int got[10]={highlight,start,first,prompt};
            memcpy(got+4,returns,sizeof returns);
            if(!hi){
                memcpy(&baseline,&D,sizeof D);
                memcpy(&events,&E,sizeof E);
                memcpy(&queue,&CMD,sizeof CMD);
                memcpy(expected,got,sizeof got);
            }
            assert(!memcmp(expected,got,sizeof got) && !memcmp(&baseline,&D,sizeof D));
            assert(!memcmp(&events,&E,sizeof E) && !memcmp(&queue,&CMD,sizeof CMD));
            n++;
        }
    }
    assert(n==24*65536);
    printf("deck start and resolution probes %d\n",n);
}
static void triggers(void){
    static const unsigned ids[]={0x106d,0x1653,0x1655,0x1185,0x12a2,0x1309,
                                 0x13e3,0x1687,0x16f5,0x17c5,0x19fe};
    int n=0,accepted=0;
    for(unsigned i=0;i<sizeof ids/sizeof *ids;i++)for(int p=0;p<2;p++)
    for(int target=0;target<=(ids[i]==0x13e3);target++){
        unsigned id=ids[i],key=2+p,low=0xe000u|(p<<9)|((1-p)<<11)|key;
        unsigned packed=((u32)p<<31)|0x384e0000u|id;
        memset(&D,0,sizeof D);
        D.turnPlayer=p;
        D.players[0].lifePoints=D.players[1].lifePoints=8000;
        D.players[p].deckCount=1;
        D.players[p].deck[0]=(Ov002CardWord){.id=id,.index=1,.player=p};
        D.records[key].id=id;
        if(target){
            Ov002Slot *s=&D.players[p].slots[0];
            s->card=(Ov002CardWord){.id=0xfa7,.index=2,.player=p};
            s->active=1;
            D.records[4+p].id=0xfa7;
        }
        LegacyEvents baseline;
        int expected=0,error=0;
        for(unsigned hi=0;hi<=65535;hi++){
            memset(&E,0,sizeof E);
            D.unk1d80=0;
            unsigned word=(hi<<16)|low;
            int ok=func_ov002_021e30b4((int)packed,key,(int)word);
            assert(E.primary_count==(unsigned)ok);
            assert(func_ov002_021e71a4() && E.secondary_count==(unsigned)ok);
            if(ok){
                PcTrigger *r=&E.entries[32];
                assert(r->id==id && r->mode==2 && r->slot==14 && r->kind==28);
                assert(r->side==p && r->index==key && r->value==word);
                assert(E.entries[0].value==word);
                /* Compare the two separately verified payloads to their
                 * zero-high baseline only after checking every bit. */
                r->value=E.entries[0].value=low;
                accepted++;
            }
            assert(ok==(id!=0x13e3 || target));
            if(!hi){memcpy(&baseline,&E,sizeof E);expected=ok;error=D.unk1d80;}
            assert(ok==expected && error==D.unk1d80 && !memcmp(&baseline,&E,sizeof E));
            n++;
        }
    }
    resolutions(ids,sizeof ids/sizeof *ids);
    assert(n==1572864 && accepted==1441792);
    printf("deck trigger attempts %d promoted %d\n",n,accepted);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    messages();
    listeners();
    triggers();
}
