#include "duel_card_tables.h"
#include "card_list.h"
extern int data_ov002_022cdc88[];
extern u16 data_ov002_022ce088[],data_ov002_022ce720[];
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_CanSpecialSummon(int side);
struct node { char pad[8]; u16 slots[5],base; };
extern u16 Ov002_GetTargetSlot(struct node *,int);
static int check_card_list(void)
{
    PcListState *list=&data_ov002_022cdc78;
    /* No active cards. Empty properties still let the original summon
     * checks classify every queried ID through Card_GetData. */
    static uint16_t indices[0x2000];
    uint32_t properties[1][2]={{0}};
    DuelCardTables table={.indices=indices,.properties=properties};
    DuelCardTables *saved=gCardData;
    gCardData=&table;
    list->count=173;
    for (int i=0;i<256;i++) {
        func_ov002_021afb64(i);
        VERIFY(list->count==173 && list->index==i);
        VERIFY(Ov002_GetChosenListCard()==data_ov002_022cdc88+i);
        data_ov002_022ce088[i]=0xab05;
        func_ov002_021aff4c(i,i);
        VERIFY(data_ov002_022ce088[i]==(i<<8|5));
        data_ov002_022ce088[i]=0;
    }
    *list=(PcListState){0};
    struct node effect={.slots={0,0,0,0,0x13},.base=127};
    data_ov002_022ce720[127]=0x0e;
    data_ov002_022ce720[0]=0x05;
    VERIFY(Ov002_GetTargetSlot(&effect,4)==0x901);
    VERIFY(Ov002_GetTargetSlot(&effect,5)==0x700);
    VERIFY(Ov002_GetTargetSlot(&effect,6)==0x201);
    data_ov002_022ce720[0]=data_ov002_022ce720[127]=0;
    for(int side=0;side<2;side++) {
        Ov002Player *p=&data_ov002_022cf16c.players[side];
        p->handCount=2;
        p->hand[1]=(Ov002CardWord){.id=4321,.index=55,.player=side};
        VERIFY(Ov002_FindCard(110+side)==(0x10b00u|(unsigned)side));
        p->handCount=0;
        VERIFY(Ov002_FindCard(110+side)==0x1000);
        VERIFY(Ov002_CanSpecialSummon(side));
        p->slots[11].flags=1u<<22;
        VERIFY(!Ov002_CanSpecialSummon(side));
        p->slots[11].flags=0;
    }
    gCardData=saved;
    return 0;
}
