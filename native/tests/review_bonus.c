#include "records.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include "menu/rewards.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Ov002_IsNewDuelBonus(int);
extern unsigned char gOv002_SubBg3Transform[];
int read_words[4],shared[0x2ec],duel[0x342],scene[0x34];
unsigned write_words[1028],save_words[0x29a];
unsigned short levels[0x4d];
#define gSave_DuelBonusSeenBits read_words
#define Ov002_IsNewDuelBonus eur_read
#include "../../src/overlay002/Ov002_IsNewDuelBonus.c"
#undef gSave_DuelBonusSeenBits
#define gSave_DuelBonusSeenBits write_words
#define Ov002_MarkDuelBonusSeen eur_set
#include "../../src/overlay002/Ov002_MarkDuelBonusSeen.c"
#undef Ov002_MarkDuelBonusSeen
#define gSharedState shared
#define data_ov002_022d016c duel
#define gOv002_DuelScene scene
#define gSave save_words
#define data_0210594c levels
#define Ov002_GetResultAmount eur_amount
#include "../../src/overlay002/Ov002_GetResultAmount.c"
#undef Ov002_GetResultAmount
#undef Ov002_IsNewDuelBonus
#undef gSave
#undef gSharedState

int main(void) {
    unsigned char *bits=(unsigned char *)&gSave+0x155c;
    Save before;
    PcMenu p={0};
    State ref={0};
    int amounts=0;
    CHECK(!Link_GetKind());
    CHECK(duel_records_load("duel-records.bin"));
    CHECK(Duel_GetBaseResultAmount(1)>0 && Duel_GetBaseResultAmount(99)>0);
    CHECK(Ov002_CalculateDuelBonus(1)>0);
    for(int k=0;k<256;k++){
        memset(&gSave,0xa5,sizeof gSave);
        for(int i=0;i<16;i++) bits[i]=(unsigned char)(k+i*73);
        memcpy(read_words,bits,16);
        memcpy(&before,&gSave,sizeof before);
        for(int i=-1;i<=128;i++){
            CHECK(Ov002_IsNewDuelBonus(i)==eur_read(i));
            CHECK(!memcmp(&before,&gSave,sizeof before));
            if(i==128) continue;
            memcpy(write_words,read_words,16);
            eur_set(i);
            Ov002_MarkDuelBonusSeen(i);
            CHECK(!memcmp(bits,write_words,16));
            memcpy(bits,read_words,16);
            CHECK(!memcmp(&before,&gSave,sizeof before));
        }
        /* Direct EUR word indexing in a fully backed guest window.
         * Use nonzero initial bits and repeat writes in both orders. */
        for(int i=4;i<1028;i++)write_words[i]=0x01010101u*k+i;
        memcpy(pc_reward_stack_words,write_words+1023,sizeof pc_reward_stack_words);
        for(int j=0;j<234;j++){
            int kind=j<117?j+1:234-j;
            int arg=(kind|0x8000)-4;
            eur_set(arg);
            Ov002_MarkDuelBonusSeen(arg);
            CHECK(!memcmp(pc_reward_stack_words,write_words+1023,sizeof pc_reward_stack_words));
            CHECK(!memcmp(&before,&gSave,sizeof before));
        }
        /* Run the linked menu and setter together with repeated rows. */
        for(int i=0;i<1028;i++)write_words[i]=i*0x01010101u+k;
        memcpy(bits,write_words,16);
        memcpy(&before,&gSave,sizeof before);
        memcpy(pc_reward_stack_words,write_words+1023,sizeof pc_reward_stack_words);
        for(int start=1;start<=117;start+=31){
            PcMenu end={.active=1,.mode=11,.closing=1};
            for(int j=0;j<31 && start+j<=117;j++){
                int kind=start+j;
                end.icons[end.count++]=kind;
                end.icons[end.count++]=kind|0x8000;
                eur_set(kind-4);
                eur_set((kind|0x8000)-4);
            }
            Ov002_UpdateDialog(&end);
            memcpy((unsigned char *)&before+0x155c,write_words,16);
            CHECK(!end.active && !memcmp(&before,&gSave,sizeof before));
            CHECK(!memcmp(pc_reward_stack_words,write_words+1023,sizeof pc_reward_stack_words));
        }
        memcpy(bits,read_words,16);
        int sum=0;
        for(int i=0;i<=96;i++){
            p.count=i;
            CHECK(Ov002_GetResultAmount(&p,116)==50*sum);
            if(i<=1){
                ref.n=i;
                ref.cards[0]=p.icons[0];
                CHECK(eur_amount(&ref,116)==50*sum);
            }
            p.icons[i]=((i+k)%118)|((k+i)%7==0?0x8000:0);
            sum+=eur_read(p.icons[i]-4);
        }
    }
    memset(&gSave,0,sizeof gSave);
    const int kinds[]={1,2,3,4,5,6,10,11,117};
    for(int lvl=0;lvl<=99;lvl++)
    for(int winner=1;winner<=3;winner++)
    for(int mode=0;mode<=3;mode++)
    for(int spirit=0;spirit<=16;spirit++)
    for(int rank=0;rank<=2;rank++)
    for(int card=0;card<=1;card++){
        shared[0x2e9]=gSharedState.opponentLevel=lvl;
        shared[0x2eb]=gSharedState.opponentFriend=(lvl%2)-1;
        duel[0x340]=gOv002_Duel.winner=winner;
        duel[0x341]=gOv002_Duel.duelKind=mode;
        scene[0x33]=card*4507;
        memcpy(gOv002_SubBg3Transform+0x14,&scene[0x33],4);
        save_words[0x299]=gSave.looks=(spirit<<20)|0x2000042;
        levels[0x40]=gSave.spiritStates[0].level=rank;
        levels[0x4c]=gSave.spiritStates[3].level=2-rank;
        levels[0x29]=gSave.level=lvl?lvl:1;
        ref.count=p.bits=lvl%9;
        ref.amount=p.f58=99*lvl+rank;
        for(unsigned j=0;j<sizeof kinds/sizeof *kinds;j++){
            CHECK(Ov002_GetResultAmount(&p,kinds[j])==eur_amount(&ref,kinds[j]));
            amounts++;
        }
    }
    printf("reward flags 33280 reads 33024 save writes 59904 scratch writes 1024 linked closes 24832 prefixes %d solo amounts\n",amounts);
    return 0;
}
