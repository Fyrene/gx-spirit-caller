#include "slot_pair.h"
#include "fits/fits.h"
extern int Card_IsUnion(int);
struct S021e7918 { char _pad[2]; unsigned short b0:1, bits1_5:5, _r:10; };
extern int Ov002_CanAttachUnionToSlot(struct S021e7918 *,int,int);
#include "activate/checks.h"
#include "duel_trigger.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

int main(int argc,char **argv)
{
    if(argc!=2 || !card_open_eur(argv[1])) return 2;
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    unsigned misses=0,trials=0;
    for(int p=0;p<2;p++) for(int j=0;j<5;j++) for(int k=0;k<2;k++)
    for(int state=0;state<4;state++){
        Ov002Duel *d=&gOv002_Duel;
        memset(d,0,sizeof *d);
        PcTrigger t={.id=0x1ad6+k,.side=p,.slot=j};
        Ov002Player *r=&d->players[p];
        r->deckCount=1;
        r->deck[0].id=0x17d2;
        r->slots[j].card.id=t.id;
        r->slots[j].active=1;
        r->slots[j].chain=state?1:0;
        d->nodes[1].kind=12;
        d->nodes[1].next=state>=2?255:0;
        d->nodes[255].kind=13;
        d->nodes[255].pair=state==2?0:0x104;
        unsigned expected=state<2?0xffff:d->nodes[255].pair;
        if(Ov002_GetCaptureSource(p,j)!=expected) return 3;
        int absent=check_Ov002_CanActivateCaptureMonster(&t,NULL);
        int present=check_Ov002_CanActivateSendSelfWithCapture(&t,NULL);
        misses+=(absent!=(state<2))+(present!=(state>=2));
        trials+=2;
    }
    printf("Slot pair: %u checks, %u differences\n",trials,misses);
    unsigned id=4000;
    while(id<7040 && !Card_IsUnion(id)) id++;
    if(id==7040) return 4;
    unsigned wrong[3]={0};
    for(int p=0;p<2;p++) for(int j=0;j<5;j++) for(int kind=9;kind<=12;kind++)
    for(int state=0;state<4;state++){
        Ov002Duel *d=&gOv002_Duel;
        memset(d,0,sizeof *d);
        PcTrigger t={.id=0x15e4,.side=p,.slot=j};
        Ov002Player *r=&d->players[p];
        r->slots[j].card.id=4507;
        r->slots[j].flags=1u<<22;
        r->slots[j].active=1;
        r->slots[j].chain=state?1:0;
        d->nodes[1].kind=12;
        d->nodes[1].next=255;
        d->nodes[255].kind=kind;
        d->nodes[255].pair=p|(7<<8);
        r->slots[7].card.id=state==1?4507:id;
        r->slots[7].active=state==3;
        int valid=state>=2 && (kind==10 || kind==11);
        int pair=d->nodes[255].pair;
        if(Ov002_FindAttachedUnion(p,j,0)!=(valid?pair:65535)) return 5;
        if(Ov002_FindAttachedUnion(p,j,1)!=(valid && state==3?pair:65535)) return 6;
        struct S021e7918 other={.b0=p,.bits1_5=6};
        wrong[0]+=check_Ov002_CanActivateEquipWithoutExistingUnion(&t,NULL)!=!valid;
        wrong[1]+=Ov002_CanAttachUnionToSlot(&other,p,j)!=!valid;
        wrong[2]+=fit_func_ov002_021e8fcc(&t,p,j)!=valid;
    }
    printf("Union %u: three callers x 160, differences %u %u %u\n",id,wrong[0],wrong[1],wrong[2]);
    misses+=wrong[0]+wrong[1]+wrong[2];
    CardData_Free();
    return misses!=0;
}
