#include "academy/game/ov013_core.h"
#include "scene_random.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void SysWork_SetTime(unsigned);
extern int Duelist_PickCardOfKind(int,int),Duelist_GetPerson(int);
extern unsigned char Card_GetOwnedCount(int);
typedef struct {short tiers[3][10];} PresentCardEntry;
extern const PresentCardEntry gDuelistGiftCards[71];
typedef unsigned long long U;
static U advance(U seed){return seed*0x5d588b656c078965ULL+0x269ec3;}
static void reset(U seed){
    gRandom=(MapRandom){seed,0x5d588b656c078965ULL,0x269ec3};
}
static unsigned char block[0x1800];
static unsigned rd(unsigned addr){
    const unsigned char *p=block+(addr-0x020b5900);
    return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;
}
static char strings[1024];
static const char *label(unsigned addr){
    unsigned p=rd(addr);
    if(p<0x020c5900 || p>=0x020c5d00)return NULL;
    return strings+(p-0x020c5900);
}
static int paths(int d,int late,int time,int clerk){
    for(int id=0;id<22;id++){
        if(id && id<10 && !clerk)continue;
        U seed=(U)(time+d*256+late*1792)*0x456789ab;
        reset(seed);
        char expected[96],out[96];
        const char *token;
        if(id<10){
            token=label(0x020b5b30+4*(id+(id && clerk==3?10:0)));
            CHECK(token);
            if(!id)snprintf(expected,sizeof expected,"/BSC/ACDM_%s.bysc",token);
            else{
                const char *name=label(0x020b59e0+4*(clerk-1));
                CHECK(name);
                snprintf(expected,sizeof expected,"/BSC/ACDM_%s_%s.bysc",name,token);
            }
        }else{
            token=label(0x020b5ab8+4*(id-10));
            CHECK(token);
            if(id==14){
                seed=advance(seed);
                int number=1+(int)(((seed>>32)*3)>>32);
                snprintf(expected,sizeof expected,"/BSC/ACDM_KABAYAMA_%s%d.bysc",token,number);
            }else snprintf(expected,sizeof expected,"/BSC/ACDM_KABAYAMA_%s.bysc",token);
        }
        Academy_GetScriptPath(id,out);
        CHECK(!strcmp(out,expected) && gRandom.state==seed);
    }
    return 0;
}
static int tiers(void){
    const unsigned char *bytes=block+0x520;
    CHECK(!memcmp(gDuelistGiftCards,bytes,4260));
    int trials=0,people=0;
    unsigned char visited[71]={0};
    for(int idArg=1;idArg<=95;idArg++){
        int person=Duelist_GetPerson(idArg);
        if(person<1 || person>=71)continue;
        const short *first=&gDuelistGiftCards[person].tiers[0][0];
        if(*first==-1 && gDuelistGiftCards[person].tiers[1][0]==0)continue;
        if(!visited[person]++)people++;
        for(int k=0;k<3;k++){
            unsigned offset=(person*30+k*10)*2;
            while(offset<4260 && bytes[offset]==255 && bytes[offset+1]==255)offset+=20;
            CHECK(offset<(unsigned)(person+1)*60);
            int n=0;
            while(offset+2*n<4260 && (bytes[offset+2*n]!=255 || bytes[offset+2*n+1]!=255))n++;
            CHECK(n>0 && n<=10 && offset+2*n<4260);
            unsigned seen=0;
            for(int j=0;j<128;j++){
                reset(j);
                U next=n==1?(U)j:advance(j);
                int idx=(int)(((next>>32)*n)>>32);
                int pos=offset+2*idx;
                int id=bytes[pos]+256*bytes[pos+1];
                CHECK(id>=4000 && id<7040);
                CHECK(Duelist_PickCardOfKind(idArg,k)==id && gRandom.state==next);
                seen|=1u<<idx;
                trials++;
            }
            CHECK(seen==(1u<<n)-1);
        }
    }
    for(int i=1;i<71;i++)if(gDuelistGiftCards[i].tiers[1][0]!=0)CHECK(visited[i]);
    printf("%d tier checks across %d populated identities\n",trials,people);
    return 0;
}
static int awards(int clerk,int seed){
    int charged=clerk?5000:0;
    gSave.spentAtTome=5001;
    gSave.spentElsewhere=9999;
    gSave.collectedPacks=2;
    gSave.packs[1].percent=100;
    gSave.packs[25].percent=80;
    gSave.packs[0].percent=79;
    unsigned short val=0;
    char *story=GetSystemWork()+0x810;
    memset(story+0x18,0x55,4);
    reset(seed);
    CHECK(Store_ChooseScripts(1)==(clerk?0x380:0x280));
    CHECK(gSave.collectedPacks==0x2000002);
    unsigned bits;
    memcpy(&bits,GetSystemWork()+0x904,4);
    CHECK(bits==0x2000000);
    CHECK(gSave.spentAtTome==5001u-(clerk==1?charged:0));
    CHECK(gSave.spentElsewhere==9999u-(clerk==1?0:charged));
    CHECK(story[0x1a]==0x55 && story[0x1b]==0x55);
    memcpy(&val,story+0x18,2);
    U next=seed;
    if(clerk){
        next=advance(next);
        unsigned pick=((next>>32)*101)>>32;
        int tier=pick<5?0:pick<30?1:2;
        if(tier)next=advance(next);
        int idx=((next>>32)*(tier+1))>>32;
        CHECK(val==gDuelistGiftCards[clerk==1?30:31].tiers[tier][idx]);
        CardData_Load(gSave.language);
        CHECK(Card_GetOwnedCount(val)==1);
        CardData_Free();
    }else CHECK(val==0x5555);
    CHECK(gRandom.state==next);
    CHECK(Store_ChooseScripts(1)==512 && gRandom.state==next);
    return 0;
}
static int arrival(int clerk,int day,int pattern){
    unsigned char *sw=(unsigned char *)GetSystemWork();
    int met=pattern&1,special=(pattern>>1)&1,mark=(pattern>>2)&1;
    gSave.system.chapter=(pattern&8)?11:10;
    sw[0x8e9]=0xa1|(met<<1);
    sw[0x8e6]=special?15:14;
    sw[0x8f9]=14; /* both notices already sent, Saturday enabled */
    for(int i=0;i<26;i++){
        gSave.packs[i].state=1;
        gSave.packs[i].unk19=0;
    }
    gSave.packs[25].unk19=mark;
    for(int repeat=0;repeat<2;repeat++){
        int flags=0;
        if(!clerk)flags=1;
        else{
            if(clerk==2 && !met){flags|=2;met=1;}
            if(day==3)flags|=4;
            if(mark){flags|=8;mark=0;}
            if(special && !day && gSave.system.chapter>=11)flags|=16;
            if(special && day==6)flags|=32;
            if(!flags)flags=64;
        }
        CHECK(Store_ChooseScripts(0)==flags);
        CHECK(sw[0x8e9]==(0xa1|(met<<1)) && gSave.packs[25].unk19==mark);
    }
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(card_main_data(0x020b5900,block,sizeof block));
    CHECK(card_main_data(0x020c5900,strings,sizeof strings));
    CHECK(!tiers());
    pc_bind_card_tables(&gOv013_Scene.gameText);
    int baseline=duel_live_bytes(0),runs=0;
    unsigned seen=0;
    for(int day=0;day<7;day++)for(int late=0;late<=1;late++)
    for(int hour=0;hour<256;hour+=8){
        memset(&gSave,0,sizeof gSave);
        gSave.language=2;
        memcpy(GetSystemWork()+0x8d4,&day,2);
        ((char *)GetSystemWork())[0x903]=late;
        SysWork_SetTime(hour);
        int clerk=Store_GetClerk();
        CHECK(clerk>=0 && clerk<=3);
        seen|=1u<<clerk;
        CHECK(!paths(day,late,hour,clerk));
        for(int variant=0;variant<16;variant++)CHECK(!arrival(clerk,day,variant));
        CHECK(!awards(clerk,runs));
        CHECK(duel_live_bytes(0)==baseline);
        runs++;
    }
    CHECK(seen==15);
    printf("%d academy path and award sets\n",runs);
    return 0;
}
