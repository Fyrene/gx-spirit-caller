#include "request/request.h"
extern int Ov002_CountFittingSlotsOf(void *,int);
extern int Ov002_CanSlotGoToGrave(int,int),Ov002_GetSlotType(int,int);
extern int Ov002_FilterManticoreOfDarknessCost(int,int,int),Ov002_FilterHandMonsterByTargetAttack(int,int,int);
extern int Ov002_GetRitualMonsterAction(int,int,int),Ov002_GetRitualTributeAction(int,int,int);
_Static_assert(offsetof(LegacyEvents,owner_handle)==0x48c && sizeof(PcTrigger)==24,"owner");
_Static_assert(offsetof(PcTrigger,ritual_index)==8 && offsetof(PcTrigger,ritual_count)==10,"request");

static int owner_filters(const DuelCardTables *cards) {
    LegacyEvents *events=&gOv002_Chain;
    Ov002Duel *d=&gOv002_Duel;
    TargetFilter discard=pc_request_filter(7,0x021f8a14),attack=pc_request_filter(7,0x021f9624);
    TargetFilter ritual=pc_request_filter(9,0x022476e8),offer=pc_request_filter(9,0x022477a0);
    CHECK(discard==Ov002_FilterManticoreOfDarknessCost && attack==Ov002_FilterHandMonsterByTargetAttack);
    CHECK(ritual==Ov002_GetRitualMonsterAction && offer==Ov002_GetRitualTributeAction);
    int trials=0,accepted=0,matching=0;
    PcTrigger outer={.id=0x16f9,.target_slots={17,23,29}},shadow=outer;
    PcTrigger *saved=pc_swap_list_owner(&outer);
    unsigned table[29];
    CHECK(card_overlay_data(2,0x120820,table,sizeof table) && !table[28]);
    for (int p=0;p<2;p++) {
        Ov002Player *row=&d->players[p];
        for (int i=1;i<1460;i++) {
            int id=cards->properties[i][0]&8191;
            if (!id) continue;
            memset(d,0,sizeof *d);
            memset(events,0,sizeof *events);
            events->owner_handle=0x5abced03;
            int pos=i%80,key=2*pos+p;
            row->handCount=pos+1;
            row->hand[pos]=(Ov002CardWord){.id=id,.index=pos,.player=p};
            d->records[key].id=id;
            PcTrigger owner={.id=0x16f9,.mode=2,.side=p};
            CHECK(pc_swap_list_owner(&owner)==&outer);
            int type=Card_GetType(id);
            int allowed=Ov002_GoesToGrave(key) && (type==11 || type==12 || type==16);
            CHECK(discard(p,11,pos)==2048*allowed && !discard(1-p,11,pos));
            accepted+=allowed;
            int slot=i%5;
            row->slots[slot].card=row->hand[pos];
            row->slots[slot].active=1;
            int usable=Ov002_CanSlotGoToGrave(p,slot);
            int kind=Ov002_GetSlotType(p,slot);
            CHECK(discard(p,slot,0)==2048*(usable && (kind==11 || kind==12 || kind==16)));
            row->slots[slot]=(Ov002Slot){0};
            d->players[1-p].slots[slot].card.id=4007;
            d->players[1-p].slots[slot].active=1;
            for (int form=0;form<2;form++) {
                owner=(PcTrigger){.id=0x17da+form,.mode=3,.side=p,.target_slots={13,15,17,19,21}};
                PcTrigger want=owner;
                CHECK(!attack(1-p,11,pos) && !attack(p,0,pos) && !memcmp(&owner,&want,sizeof want));
                want.target_slots[2]=Card_GetAttackOrUnknown(id);
                int fits=Card_IsMonster(id) && want.target_slots[2]!=65535 &&
                         Ov002_CountFittingSlotsOf(&want,1-p);
                CHECK(attack(p,11,pos)==2048*fits && !memcmp(&owner,&want,sizeof want));
                matching+=fits;
            }
            CHECK(pc_swap_list_owner(&outer)==&owner && !memcmp(&outer,&shadow,sizeof outer));
            CHECK(events->owner_handle==0x5abced03);
            trials++;
        }
        for (int i=0;i<28;i++) {
            memset(d,0,sizeof *d);
            memset(events,0,sizeof *events);
            int monster=table[i]&8191,spell=(table[i]>>13)&8191,level=table[i]>>26;
            CHECK(monster && spell && level);
            PcTrigger owner={.id=spell,.side=p,.ritual_index=0xffff};
            CHECK(pc_swap_list_owner(&owner)==&outer);
            row->hand[0]=(Ov002CardWord){.id=monster,.player=p,.index=1};
            d->records[2+p].id=monster;
            row->handCount=1;
            CHECK(!ritual(1-p,11,0) && !ritual(p,0,0) && owner.ritual_index==65535);
            CHECK(!ritual(p,11,0));
            row->hand[1]=(Ov002CardWord){.id=4007,.player=p,.index=2};
            d->records[4+p].id=4007;
            row->handCount=2;
            CHECK(ritual(p,11,0)==2048 && owner.ritual_index==i);
            CHECK(events->target==level && events->attempt==255);
            CHECK(offer(p,11,1)==2048);
            events->list_start=127;
            events->list_ring[0]=4+p;
            owner.ritual_count=2;
            CHECK(!offer(p,11,1));
            CHECK(pc_swap_list_owner(&outer)==&owner && !memcmp(&outer,&shadow,sizeof outer));
        }
    }
    CHECK(trials==2918 && accepted==142 && matching==128 && pc_swap_list_owner(saved)==&outer);
    printf("%d hand rows, %d discard accepts, %d fitting attacks, 56 rituals\n",trials,accepted,matching);
    return 0;
}
