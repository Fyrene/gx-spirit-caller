#include "battle/snapshot.h"
extern unsigned gOv002_SavedTargetCopies[],gOv002_SavedTargetCounts[];
_Static_assert(offsetof(Ov002Duel,records)==0x10e4 && sizeof(Ov002CardRecord)==4 &&
               offsetof(AttackSnapshot,allowed)==48 && sizeof(Ov002Battle)==0x130,"EUR battle");
static int attack_rows(void){
    Ov002Duel *d=&data_ov002_022cf16c;
    Ov002Battle *b=&gOv002_Battle;
    unsigned char *raw=(unsigned char *)d;
    CHECK((void *)&gOv002_AttackSnapshot==(unsigned char *)b+0xec);
    CHECK((void *)gOv002_SavedTargetCopies==(unsigned char *)b+0xf4);
    CHECK((void *)gOv002_SavedTargetCounts==(unsigned char *)b+0x108);
    unsigned rows=0;
    for(unsigned p=0;p<2;p++) for(unsigned key=0;key<256;key++) for(unsigned count=0;count<4;count++){
        memset(d,0,sizeof *d);
        *b=(Ov002Battle){.player=p,.other=1-p,.slot=key%5};
        unsigned expected[17]={key,count};
        for(unsigned j=0;j<=5;j++){
            unsigned who=j==5?p:1-p,pos=j==5?key%5:j;
            unsigned copy=j==5?key:(key+1+31*j)%256;
            unsigned age=j==5?count:(count+j)%4;
            unsigned id=j==5 || (j+key)%2 ? 4507 : 0;
            u32 word=id|((copy&1)<<13)|((copy>>1)<<22)|0xc0000000u;
            u32 record=id|(age<<13)|0xaced8000u;
            memcpy(raw+who*0x868+0x30+20*pos,&word,4);
            memcpy(raw+0x10e4+4*copy,&record,4);
            if(j<5){
                expected[2+j]=copy;
                expected[7+j]=age;
                expected[12+j]=id!=0;
            }
        }
        struct { unsigned left; AttackSnapshot snap; unsigned right; } dst={.left=11,.right=33};
        Ov002_SaveAttackChoices(&dst.snap);
        CHECK(dst.left==11 && dst.right==33 && !memcmp(&dst.snap,expected,68));
        Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
        CHECK(!memcmp((unsigned char *)b+0xec,expected,68));
        for(unsigned j=0;j<5;j++){
            b->otherSlot=j;
            CHECK(!Ov002_HaveBattleParticipantsChanged());
            gOv002_SavedTargetCounts[(j+1)%5]^=1;
            CHECK(!Ov002_HaveBattleParticipantsChanged());
            gOv002_SavedTargetCounts[(j+1)%5]^=1;
            gOv002_SavedTargetCopies[j]^=1;
            CHECK(Ov002_HaveBattleParticipantsChanged());
            gOv002_SavedTargetCopies[j]^=1;
            d->records[expected[2+j]].count^=1;
            CHECK(Ov002_HaveBattleParticipantsChanged());
            b->direct=1;
            CHECK(!Ov002_HaveBattleParticipantsChanged());
            d->records[key].count^=1;
            CHECK(Ov002_HaveBattleParticipantsChanged());
            d->records[key].count^=1;
            d->records[expected[2+j]].count^=1;
            b->direct=0;
            rows++;
        }
        d->players[p].slots[b->slot].card.player^=1;
        CHECK(Ov002_HaveBattleParticipantsChanged());
    }
    memset(d,0,sizeof *d);
    *b=(Ov002Battle){0};
    printf("%u battle targets and 2048 paired attack snapshots\n",rows);
    return 0;
}
