/* Exercise EUR immunity branches with native slot, node and event storage. */
#include "list_owner.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern int Card_IsMonster(int);
extern unsigned Card_GetIcon(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int Ov002_GetSpellImmunityMask(int,int);
_Static_assert(offsetof(Ov002Player,slots)==48 && sizeof(Ov002Player)==0x868,"player");
_Static_assert(offsetof(Ov002Slot,active)==8 && offsetof(Ov002Slot,flags)==16 && sizeof(Ov002Slot)==20,"slot");
_Static_assert(offsetof(LegacyEvents,immunity_blocked)==0x5c4,"global block");

int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    const int ids[]={0,4507,0x12a8,0x13cd,0x1706,0x1709,0x164e,0x1742,0x17d1,0x17d3,0x1814,0x181a};
    const int fields[]={0,0x10f4,0x150b};
    Ov002Duel *d=&data_ov002_022cf16c;
    int cases=0;
    for(int side=0;side<2;side++)
    for(int slot=0;slot<=5;slot++){
        memset(d,0,sizeof *d);
        Ov002Slot *s=&d->players[side].slots[slot];
        for(int i=0;i<12;i++)
        for(int f=0;f<3;f++)
        for(unsigned bits=0;bits<128;bits++)
        for(int gate=0;gate<3;gate++){
            s->card.id=ids[i];
            s->active=gate!=1;
            s->flags=bits;
            d->fieldSpell=fields[f];
            data_ov002_022ce288.immunity_blocked=gate==2;
            int expect=0;
            if(!gate && slot<5 && !(bits&70) && i>=2)
                expect=i>=10 ? 2 : (i>=6 || f ? 3 : 0);
            CHECK(Ov002_GetSpellImmunityMask(side,slot)==expect);
            cases++;
        }
    }
    data_ov002_022ce288.immunity_blocked=0;
    for(int side=0;side<2;side++)
    for(int slot=0;slot<5;slot++)
    for(int mask=0;mask<4;mask++)
    for(int type=5;type<=12;type++)
    for(int off=0;off<2;off++){
        memset(d,0,sizeof *d);
        Ov002Slot *s=&d->players[side].slots[slot];
        s->card.id=4507;
        s->active=1;
        s->chain=1;
        for(int k=0;k<2;k++){
            int who=side^k;
            Ov002Slot *src=&d->players[who].slots[9];
            src->card.id=mask&(2>>k)?0x1693:0;
            src->active=1;
            src->flags=off<<6;
            d->nodes[k+1]=(Ov002Node){.pair=who+9*256,.kind=type,.next=k?0:2};
        }
        CHECK(Ov002_GetSpellImmunityMask(side,slot)==(type>=6 && type<=11 && !off?mask:0));
        cases++;
    }
    for(int side=0;side<2;side++)
    for(int owner=0;owner<2;owner++)
    for(int effect=0;effect<2;effect++)
    for(int off=0;off<2;off++)
    for(int global=0;global<2;global++){
        memset(d,0,sizeof *d);
        Ov002Slot *target=&d->players[side].slots[0];
        target->card.id=0x1636;
        target->active=1;
        target->flags=effect<<10;
        int id=global?0x1667:0x17a1;
        int index=Card_IsMonster(id)?4:(Card_GetIcon(id)==2?10:9);
        Ov002Slot *source=&d->players[owner].slots[index];
        source->card.id=id;
        source->active=!off;
        int want=effect || off ? 0 : (global?3:(side==owner?2:1));
        CHECK(Ov002_GetSpellImmunityMask(side,0)==want);
        cases++;
    }
    CardData_Free();
    printf("%d immunity checks\n",cases);
}
