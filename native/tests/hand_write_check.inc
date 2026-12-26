extern int Ov002_CountEnabledCardsWithCounter(int,int,int);
extern int Card_IsFusion(int),Card_IsElementalHero(int);
extern unsigned Card_GetLevel(int);
static void check_draw_destinations(void)
{
    uint16_t indices[]={0,1,2,3};
    uint32_t properties[][2]={{0,0x401},{0,0x602},{0,9},{0,0x703}};
    DuelCardTables table={.indices=indices,.properties=properties};
    DuelCardTables *saved=gCardData;
    gCardData=&table;
    CHECK(Card_IsElementalHero(0x18a6) && !Card_IsElementalHero(4000));
    CHECK(Card_IsFusion(4001) && Card_IsFusion(4003) && !Card_IsFusion(4000));
    CHECK(Card_GetLevel(4000)==4 && Card_GetLevel(4001)==6);
    for (int side=0;side<2;side++) {
        Ov002Duel *duel=&data_ov002_022cf16c;
        memset(duel,0,sizeof *duel);
        Ov002Player *p=&duel->players[side],*other=&duel->players[side^1];
        p->slots[0]=p->slots[5]=(Ov002Slot){.card.id=4000,.active=1,.counter=9};
        CHECK(Ov002_CountEnabledCardsWithCounter(side,4000,9)==1);
        p->slots[0].flags=1u<<6;
        CHECK(!Ov002_CountEnabledCardsWithCounter(side,4000,9));
        properties[0][1]|=0x80;
        CHECK(Ov002_CountEnabledCardsWithCounter(side,4000,9)==1);
        CHECK(!Ov002_CountEnabledCardsWithCounter(side,4000,8));
        properties[0][1]&=~0x80u;
        Ov002CardWord card={.index=70,.player=side^1};
        CHECK(!Ov002_AddToHand(side,&card));
        card.id=4002;
        CHECK(Ov002_AddToHand(side,&card)==1 && !p->handCount && !other->extraCount);
        card.id=4000;
        Ov002_PutOnBottomOfDeck(side,&card);
        card.id=4001;
        Ov002_PutOnBottomOfDeck(side,&card);
        CHECK(func_ov002_021ba4ec(side)==1 && p->handCount==1 && p->deckCount==1);
        CHECK(p->hand[0].id==4000 && p->hand[0].index==70 && p->deck[0].id==4001);
        CHECK(func_ov002_021ba4ec(side)==1 && !p->deckCount && !p->extraCount);
        CHECK(other->extraCount==1 && !memcmp(other->extra,&card,sizeof card));
        card.id=4003;
        CHECK(Ov002_AddToHand(side,&card)==2 && other->extra[1].id==4003);
        CHECK(!func_ov002_021ba4ec(side) && p->handCount==1 && !other->handCount);
    }
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    gCardData=saved;
}
