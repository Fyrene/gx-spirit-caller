/* Run after duel_probe.py has verified and prepared the private EUR data. */
#include "effects/effects.h"
#include "card_list.h"
#include "card_genre.h"
#include "list_owner.h"
#include "duel_card_tables.h"
#include <stdio.h>
#include <string.h>

extern int Ov002_ListCards(int player, int card, int value);
extern unsigned Card_GetIcon(int id);
extern unsigned Card_GetType(int id);
extern Ov002CardWord gOv002_CardListCards[];
static uint32_t properties[1460][2];
static uint16_t indices[3040];
static unsigned char genres[1460][8];
#define REQUIRE(expr) do { if (!(expr)) { fprintf(stderr,"EUR activation line %d\n",__LINE__); return 1; } } while (0)

#include "attack_eur.inc"
#include "rotation_eur.inc"
#include "menu_eur.inc"
int main(void)
{
    FILE *f=fopen("build/card-lookup.bin","rb");
    REQUIRE(f && fread(properties,sizeof properties,1,f)==1);
    REQUIRE(fread(indices,sizeof indices,1,f)==1 && fgetc(f)==EOF);
    fclose(f);
    f=fopen("build/card-genre.bin","rb");
    REQUIRE(f && fread(genres,sizeof genres,1,f)==1 && fgetc(f)==EOF);
    fclose(f);
    DuelCardTables data={.properties=properties,.indices=indices};
    gCardData=&data;
    REQUIRE(!duel_mount_genre(genres,sizeof genres-1));
    REQUIRE(duel_mount_genre(genres,sizeof genres));
    for (unsigned i=0; i<3040; ++i) {
        REQUIRE(indices[i]<1460);
        for (int bit=0; bit<64; ++bit)
            REQUIRE(Card_HasGenre(4000+i,bit)==((genres[indices[i]][bit/8]>>(bit%8))&1));
    }
    REQUIRE(Card_GetType(0x19b7)==23 && Card_GetIcon(0x19b7)==0);
    REQUIRE(Card_GetType(0x1257)==23 && Card_GetIcon(0x1257)==0);
    REQUIRE(Card_GetType(0x1537)==22);
    LegacyEvents *events=&gOv002_Chain;
    for (int side=0; side<2; ++side) {
        Ov002Player *p=&gOv002_Duel.players[side];
        PcTrigger *card=&events->entries[1];
        *card=(PcTrigger){.id=0x1537,.side=side,.slot=7};
        REQUIRE(!Ov002_CanActivateEffect(card,NULL));
        p->slots[4].card.id=0x14b4;
        REQUIRE(Ov002_CanActivateEffect(card,NULL));
        p->slots[4].active=1;
        REQUIRE(!Ov002_CanActivateEffect(card,NULL));
        /* Exercise the complete list dispatcher. 1935 is a script key.
         * Its candidates and their property records come from the EUR tables. */
        card->id=0x1935;
        p->slots[7].serial=1;
        p->graveCount=3;
        p->grave[0].id=0x1537;
        p->grave[1].id=0x19b7;
        p->grave[2].id=0x1257;
        PcTrigger *saved=pc_swap_list_owner(card);
        REQUIRE(Ov002_ListCards(side,card->id,0)==1);
        REQUIRE(gOv002_CardListCards[0].id==0x1257 && card->id==0x1935);
        events->depth=1;
        events->entries[0].id=0x132e;
        REQUIRE(Ov002_ListCards(side,card->id,0)==2);
        REQUIRE(gOv002_CardListCards[0].id==0x19b7 && gOv002_CardListCards[1].id==0x1257);
        REQUIRE(pc_swap_list_owner(saved)==card && card->id==0x1935);
        memset(events,0,sizeof *events);
        memset(p,0,sizeof *p);
        /* EUR ritual record 1 requires monster 4366 plus eight levels. */
        extern int Ov002_GetRitualTributeAction(int,int,int), Ov002_GetRemainingRitualLevel(void);
        extern void write_target_word(int,u16);
        extern u16 read_target_word(int);
        *card=(PcTrigger){.id=4677,.side=side};
        p->hand[0]=(Ov002CardWord){.id=4366,.player=side,.index=1};
        p->hand[1]=(Ov002CardWord){.id=4007,.player=side,.index=2};
        gOv002_Duel.records[2+side].id=4366;
        gOv002_Duel.records[4+side].id=4007;
        p->handCount=1;
        REQUIRE(!Ov002_CanActivateEffect(card,NULL));
        p->handCount=2;
        REQUIRE(Ov002_CanActivateEffect(card,NULL));
        REQUIRE(card->ritual_index==1 && events->target==8 && events->attempt==255);
        REQUIRE(Ov002_GetRemainingRitualLevel()==8);
        saved=pc_swap_list_owner(card);
        REQUIRE(Ov002_GetRitualTributeAction(side,11,1)==0x800);
        events->list_start=127;
        write_target_word(127,(u16)(4+side));
        card->ritual_count=1;
        REQUIRE(events->list_ring[127]==4+side);
        REQUIRE(Ov002_GetRitualTributeAction(side,11,1)==0);
        events->list_ring[127]=0;
        REQUIRE(read_target_word(127)==0);
        events->list_ring[0]=(u16)(4+side);
        card->ritual_count=2;
        REQUIRE(Ov002_GetRitualTributeAction(side,11,1)==0);
        REQUIRE(pc_swap_list_owner(saved)==card);
        memset(events,0,sizeof *events);
        memset(p,0,sizeof *p);
    }
    REQUIRE(!check_attacks());
    REQUIRE(!check_rotations());
    REQUIRE(!check_menu_owner());
    gCardData=NULL;
    duel_mount_genre(NULL,0);
    puts("EUR 194560 genre bits, effect target nested grave list and ritual for both players OK");
    return 0;
}
