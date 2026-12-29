#include "duel_card_tables.h"
#include "card_list.h"
extern int gOv002_CardListCards[];
extern u16 gOv002_CardListAreas[];
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_CanSpecialSummon(int side);
struct node { char pad[8]; u16 slots[5],base; };

static int check_card_list(void)
{
    PcListState *list=&gOv002_CardList;
    /* No active cards. Empty properties still let the original summon
     * checks classify every queried ID through Card_GetData. */
    static uint16_t indices[0x2000];
    uint32_t properties[1][2]={{0}};
    DuelCardTables table={.indices=indices,.properties=properties};
    DuelCardTables *saved=gCardData;
    gCardData=&table;
    list->count=173;
    for (int i=0;i<256;i++) {
        Ov002_SetChosenListIndex(i);
        VERIFY(list->count==173 && list->index==i);
        VERIFY(Ov002_GetChosenListCard()==(void *)(gOv002_CardListCards+i));
        gOv002_CardListAreas[i]=0xab05;
        Ov002_SetListSelectionOrder(i,i);
        VERIFY(gOv002_CardListAreas[i]==(i<<8|5));
        gOv002_CardListAreas[i]=0;
    }
    *list=(PcListState){0};
    struct node effect={.slots={0,0,0,0,0x13},.base=127};
    gOv002_ExtraTargets.raw[127]=0x0e;
    gOv002_ExtraTargets.raw[0]=0x05;
    VERIFY(Ov002_GetTargetSlot((void *)&effect,4)==0x901);
    VERIFY(Ov002_GetTargetSlot((void *)&effect,5)==0x700);
    VERIFY(Ov002_GetTargetSlot((void *)&effect,6)==0x201);
    gOv002_ExtraTargets.raw[0]=gOv002_ExtraTargets.raw[127]=0;
    for(int side=0;side<2;side++) {
        Ov002Player *p=&gOv002_Duel.players[side];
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
