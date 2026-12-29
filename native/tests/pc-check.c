#include "list_owner.h"
#include "script_player.h"
#include "chain.h"
/* Exercise the production C modules against unmodified readers and
 * writers from overlay 2, with the shared duel state. */
#include "../pc/duel.h"
#include "../pc/deck_write.h"
#include "activation.h"
#include "duel_trigger.h"
#include "board_message.h"
#include "outcome.h"
#include "reaction_step.h"
#include "duel_card_tables.h"
#include "duel_commands.h"
#include <string.h>
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

extern int check_duel_storage(void);
extern struct { int mode, player; } gOv002_DuelInfo;

extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_GetActiveSelectionKind(void);
extern int Ov002_IsKind1SelectionActive(unsigned short *active);

#define CHECK(test) do { if (!(test)) { \
    fprintf(stderr, "line %d failed %s\n", __LINE__, #test); exit(1); \
} } while (0)

static void check_keys(void)
{
    PcKeys k = {.rapid_delay=10, .rapid_rate=3};
    pc_keys_update(&k, 0xc001);
    CHECK(k.pressed==1 && k.repeat==1 && k.rapid==1);
    for (int i=1; i<=32; ++i) {
        pc_keys_update(&k,1);
        CHECK(k.current==1 && k.previous==1 && k.pressed==0);
        CHECK(k.repeat==(i>=20 && (i-20)%6==0));
        CHECK(k.rapid==(i>=10 && (i-10)%3==0));
    }
    pc_keys_update(&k,3);
    CHECK(k.pressed==2 && k.repeat==2 && k.repeat_count==0);
    pc_keys_update(&k,0);
    CHECK(k.previous==3 && !k.current && !k.pressed);
}

static void check_selection(int side)
{
    Ov002Duel *d=&gOv002_Duel;
    unsigned short visible=1;
    gOv002_DuelInfo.player=side;
    d->duelStep=1;
    d->turnStep=1;
    d->stepState=5;
    d->linkEnded=13;
    d->selectionActive=0;
    d->actionRunning=1;
    Ov002_StartLocalSelection(1);
    CHECK(!d->actionRunning && !d->selectionDone && d->selectionPlayer==side);
    CHECK(!Ov002_GetActiveSelectionKind());
    d->selectionActive=1;
    CHECK(Ov002_GetActiveSelectionKind()==1 && Ov002_IsKind1SelectionActive(&visible));
    Ov002CardWord card={.id=4123, .index=112, .player=side};
    pc_select_card(d,side,13,0,12,card,0);
    CHECK(!Ov002_GetActiveSelectionKind() && !Ov002_IsKind1SelectionActive(&visible));
    CHECK(d->selectionDone && !d->actionRunning && d->selectedAction==12);
    CHECK(d->selectedCopy==224+side && d->selectedId==4123);
    CHECK(d->selectedPlayer==side && d->selectedArea==13);
    CHECK(d->duelStep==1 && d->turnStep==1 && d->stepState==5 && d->linkEnded==13);
    pc_draw_selection(d);
    CHECK(d->stepState==6 && !d->actionRunning);
    d->stepState=5;
    Ov002_StartLocalSelection(2);
    CHECK(Ov002_GetActiveSelectionKind()==2 && !Ov002_IsKind1SelectionActive(&visible));
    pc_select_card(d,side,2,1,11,card,4567);
    pc_draw_selection(d);
    CHECK(d->stepState==4 && d->actionRunning);
    d->stepState=5;
    Ov002_StartLocalSelection(1);
    pc_draw_selection(d);
    CHECK(d->stepState==4 && !d->actionRunning);
    CHECK(d->selectedId==4567 && d->selectedIndex==1 && d->selectedCopy==224+side);
}

static void check_record_boundaries(int side)
{
    Ov002Duel *d=&gOv002_Duel;
    memset(d,0,sizeof *d);
    Ov002Player *p=&d->players[side];
    unsigned char expected[sizeof *d]={0};
    unsigned char *row=expected+0x868*side;
    for (unsigned i=0;i<80;i++) {
        unsigned word=0x5ab00000u+i*0x103fu, count=i+1;
        Ov002CardWord card;
        memcpy(&card,&word,4);
        Ov002_PutOnBottomOfDeck(side,&card);
        memcpy(row+0x260+4*i,&word,4);
        memcpy(row+0x10,&count,4);
        if (i<30) {
            Ov002_AddToExtraDeck(side,&card);
            memcpy(row+0x3a0+4*i,&word,4);
            memcpy(row+0x18,&count,4);
        }
        CHECK(!memcmp(d,expected,sizeof *d));
        p->hand[i].id=i%2?0x1551:0x14f9;
        memcpy(row+0x120+4*i,&p->hand[i],4);
        p->handCount=count;
        memcpy(row+12,&count,4);
        CHECK(Ov002_CountInHand(side,0x154f)==(int)count && !Ov002_CountInHand(side^1,0x154f));
    }
    for (unsigned mask=0;mask<4096;mask++) {
        int n=0;
        for (int i=0;i<12;i++) {
            p->slots[i].card.id=(mask>>i)&1;
            if (i<5) n+=p->slots[i].card.id;
        }
        CHECK(Ov002_CountMonsters(side)==n);
    }
    for (int i=0;i<12;i++) for (int kind=0;kind<16;kind++) {
        p->slots[i].chain=255;
        d->nodes[255]=(Ov002Node){.pair=0x151e,.kind=kind,.value=65535,.next=1};
        d->nodes[1]=(Ov002Node){.pair=0x151e,.kind=3,.value=0};
        for (int want=0;want<16;want++) {
            int idx=kind==want && kind<6 ? 255 : want==3 ? 1 : 0;
            CHECK(Ov002_FindEffectNodeByKind(255,0x151e,want)==(idx?&d->nodes[idx]:NULL));
            CHECK(Ov002_SlotHasEffectKind(side,i,0x151e,want)==!!idx);
            CHECK(Ov002_GetSlotEffectValueByKind(side,i,0x151e,want)==(idx==255?65535:idx?0:-1));
        }
        CHECK(Ov002_SlotHasEffect(side,i,0x151e) && !Ov002_SlotHasEffect(side,i,0x151f));
        d->nodes[255].next=0;
        CHECK(Ov002_SlotHasEffect(side,i,0x151e)==(kind<6));
    }
    memset(d,0,sizeof *d);
}

static void check_queries(int side)
{
    Ov002Duel *d = &gOv002_Duel;
    memset(d, 0, sizeof *d);
    Ov002Player *p = &d->players[side];
    p->handCount = 5;
    for (unsigned i = 0; i < 5; ++i)
        p->hand[i].id = 0xfbb - i;
    CHECK(Ov002_HasExodiaInHand(side) && !Ov002_HasExodiaInHand(side ^ 1));
    p->hand[3].id = 0xfa6;
    p->hand[5].id = 0xfa7;
    CHECK(!Ov002_HasExodiaInHand(side) && Ov002_CountInHand(side, 0xfa7) == 1);
    p->slots[0].card.id = p->slots[4].card.id = p->slots[5].card.id = 12;
    CHECK(Ov002_CountMonsters(side) == 2 && !Ov002_CountMonsters(side ^ 1));
    p->slots[11].chain = 1;
    d->nodes[1] = (Ov002Node){.pair=0x151e, .kind=6, .next=2};
    d->nodes[2] = (Ov002Node){.pair=0x151e, .kind=1, .next=3};
    d->nodes[3] = (Ov002Node){.pair=0x151e, .kind=5, .value=65535};
    CHECK(Ov002_FindEffectNode(1, 0x151e) == &d->nodes[2]);
    CHECK(Ov002_FindEffectNodeByKind(1, 0x151e, 5) == &d->nodes[3]);
    CHECK(!Ov002_SlotHasEffectKind(side, 11, 0x151e, 6));
    CHECK(Ov002_SlotHasEffectKind(side, 11, 0x151e, 5));
    CHECK(Ov002_GetSlotEffectValueByKind(side, 11, 0x151e, 5) == 65535);
    CHECK(Ov002_GetSlotEffectValueByKind(side ^ 1, 11, 0x151e, 5) == -1);
    CHECK(Ov002_SlotHasEffect(side, 11, 0x151e));
    d->nodes[1].next = 0;
    CHECK(!Ov002_SlotHasEffect(side, 11, 0x151e));
}

static void check_reactions(int side)
{
    PcReactions q = {.blocked=1, .step=12};
    pc_queue_reaction(&q, side, 25, 0);
    CHECK(!q.count && !q.running && q.step == 12);
    q.blocked = 0;
    pc_queue_reaction(&q, side, 25, 0xabcdefff);
    CHECK(q.running == 1 && q.step == 0 && q.player == side && !q.result);
    CHECK(q.batches == 1 && q.count == 1 && q.kind[0] == 25);
    q.step = 50;
    pc_next_responder(&q, side);
    CHECK(q.running && q.player == 1 - side && !q.step && q.count == 1);
    q.step = 50;
    pc_next_responder(&q, side);
    CHECK(!q.running && !q.count && q.player == side && q.step == 50);
    pc_queue_reaction(&q, side, 3, 0xabcdefff);
    CHECK(q.batches == 2 && q.player == 1 - side);
    q.active = 1;
    for (int i = 1; i < REACTION_LIMIT; ++i)
        pc_queue_reaction(&q, side, 4, i);
    CHECK(q.player == 1 - side && q.value[31] == 31);
    pc_queue_reaction(&q, side, 23, 0x87654321);
    CHECK(q.player == 1 - side && q.count == 32 && q.batches == 2);
    u16 words[97];
    CHECK(pc_reaction_payload(&q, words) == 97);
    CHECK(words[0] == 32 && words[1] == 3 && words[2] == 0xefff && words[3] == 0xabcd);
    CHECK(words[94] == 23 && words[95] == 0x4321 && words[96] == 0x8765);
}

static void check_prompt(void)
{
    static char strings[] = "self\0other\0question\0empty\0end\0";
    int offsets[596] = {[0xc5]=0, [0xc6]=5, [0x10d]=11, [0xcc]=20, [0xce]=26};
    DuelCardTables tables = {.dialog=strings, .dialog_offsets=offsets};
    PcReactions q = {0};
    char text[REACTION_TEXT_SIZE];
    gCardData = &tables;
    pc_queue_reaction(&q, 0, 25, 0);
    CHECK(pc_reaction_prompt(text, &q, 0, 0, 0, 1) && !strcmp(text,"self\nquestion"));
    q.value[0] = 1u << 9;
    CHECK(pc_reaction_prompt(text, &q, 0, 0, 0, 1) && !strcmp(text,"other\nquestion"));
    CHECK(pc_reaction_prompt(text, &q, 1, 0, 0, 1) && !strcmp(text,"self\nquestion"));
    CHECK(pc_reaction_prompt(text, &q, 1, 0, 0, 0) && !strcmp(text,"empty\nend"));
    q.count = 0;
    CHECK(pc_reaction_prompt(text, &q, 0, 0, 0, 1) && !strcmp(text,"question"));
    gCardData = NULL;
}

static PcActivation active;
static int calls, accept;
static int check_presence(void *card, void *context)
{
    CHECK(pc_list_owner() == card);
    CHECK(active.owner == card);
    return *(int *)context;
}
static int check_slot(void *card, int side, int slot)
{
    CHECK(pc_list_owner() == card);
    CHECK(active.owner == card && slot < 11);
    CHECK(side != 0 || slot != 3);
    ++calls;
    return side == 1 && slot == accept;
}
static void check_activation(void)
{
    Ov002Duel duel = {0};
    int flag = 19, result = 0;
    PcTrigger outer={0}, inner={0};
    PcTrigger *before=pc_swap_list_owner(&outer);
    active = (PcActivation){ &outer, &flag };
    duel.players[0].slots[3].flags = 4;
    CHECK(!pc_can_activate(&duel, &active, &inner, &result, check_presence, check_slot));
    CHECK(!calls && flag == 19 && active.owner == &outer);
    result = 2;
    CHECK(pc_can_activate(&duel, &active, &inner, &result, check_presence, check_slot));
    CHECK(!calls && flag == 19 && active.owner == &outer);
    result = 1;
    accept = 10;
    CHECK(pc_can_activate(&duel, &active, &inner, &result, check_presence, check_slot));
    CHECK(calls == 21 && !flag && active.owner == &outer);
    accept = 11;
    CHECK(!pc_can_activate(&duel, &active, &inner, NULL, NULL, check_slot));
    CHECK(calls == 42 && active.owner == &outer);
    CHECK(pc_swap_list_owner(before)==&outer);
    CHECK(pc_can_activate(&duel, &active, &inner, NULL, NULL, NULL));
}

/* Test coordinates in the shared XYZ table. The actual position and message
 * routines run against both sides with nonzero hand scroll. */
extern short gOv002_DuelEffectAreaPositions[][3];
extern char gOv002_HandViews[];
static void *closed;
static void record_close(void *effect) { closed = effect; }

static void check_board_message(void)
{
    BoardMessage msg = {0};
    int count = 4, scroll = 1;
    gOv002_DuelInfo.player = 0;
    for (int side=0; side<2; ++side) {
        memcpy(gOv002_HandViews+side*0xcc+0xa4,&count,4);
        memcpy(gOv002_HandViews+side*0xcc+0xa8,&scroll,4);
    }
    gOv002_DuelEffectAreaPositions[11][0] = 200;
    BoardCard cursor[] = {{0,11,3,0},{1,11,3,0}};
    pc_set_message(&msg,4,0,cursor,record_close);
    CHECK(msg.position[0]==230 && msg.selected.side==0);
    pc_set_message(&msg,5,0,cursor,record_close);
    CHECK(msg.position[0]==-230 && msg.selected.side==1);
    msg.source = msg.active[1] = cursor[1];
    msg.effects[1] = &msg;
    pc_set_message(&msg,12,0,cursor,record_close);
    CHECK(closed==&msg && msg.duration==10 && msg.active[1].slot==31);
    CHECK(msg.previous[1].slot==11 && !msg.effects[0]);
    closed = NULL;
    pc_set_message(&msg,17,0,cursor,record_close);
    CHECK(!closed);
    gOv002_DuelEffectAreaPositions[11][0] = 0;
}

#include "material_override.inc"
#include "target_check.inc"
#include "control_check.inc"
extern void check_card_text_suite(void);
#include "hand_write_check.inc"
#include "script_request_check.inc"
#include "sprite_list.h"
#include "resources.h"
#include "nitro/mi.h"
#include "nitro/fx_mtx.h"
extern int check_pools(void);
extern int Script_SendSpriteLists(void);
extern unsigned char host_io[8192],host_oam[2048];
static void check_transfers(void) {
    unsigned *scratch = Memory_AllocForGroup(32, 8, 1);
    MIi_CpuClearFast(0x12345678, scratch, 32);
    struct Mtx22 scale;
    MTX_SetScale22_(&scale,4096,4096);
    G2x_SetBGyAffine_((uintptr_t)(scratch+2),&scale,0,0,3,4);
    CHECK(scratch[0]==0x12345678 && scratch[2]==256 && scratch[3]==(256u<<16));
    CHECK(scratch[4]==3*256 && scratch[5]==4*256 && scratch[7]==0x12345678);
    if ((uintptr_t)scratch>=0x04000000 && (uintptr_t)scratch<0x08000000)
        puts("Host block in legacy address range OK");
    Memory_FreeBlock(scratch);
    CHECK(check_pools());
    SpriteList_Create(3);
    extern void test_sprite_write(int,int,unsigned);
    test_sprite_write(1,0,1234);
    test_sprite_write(2,31,5678);
    ScriptPlayer_SetOption(0,0);
    CHECK(Script_SendSpriteLists());
    ScriptPlayer_SetOption(0,1);
    CHECK(Script_SendSpriteLists());
    uint32_t words[2];
    memcpy(words,host_oam,4);
    memcpy(words+1,host_oam+1024,4);
    CHECK(words[0]==1234 && words[1]==5678);
    CHECK(Script_SendSpriteLists());
    memcpy(words,host_oam,4);
    memcpy(words+1,host_oam+1024,4);
    CHECK(words[0]==192 && words[1]==192);
    SpriteList_Free(1);
    SpriteList_Free(2);
    ScriptPlayer_SetOption(0,0);
}
static void check_affine(void) {
    struct Mtx22 m;
    uint32_t reg[4];
    MTX_SetScale22_(&m,3072,3072);
    G2x_SetBGyAffine_(0x04001030,&m,128,16,-12,-88);
    memcpy(reg,host_io+0x1030,sizeof reg);
    CHECK(reg[0]==192 && reg[1]==192u<<16);
    CHECK((int32_t)reg[2]==23*256 && (int32_t)reg[3]==-62*256);
    MTX_Rot22_(&m,4096,0);
    G2x_SetBGyAffine_((uintptr_t)reg,&m,128,16,0,0);
    CHECK(reg[0]==256u<<16 && reg[1]==0xff00);
    CHECK(reg[2]==112*256 && reg[3]==144*256);
    puts("BG affine scale, rotation, registers and shadow passed");
}
int main(void)
{
    CHECK(sizeof(void *)==8);
    int storage_error=check_duel_storage();
    if (storage_error) fprintf(stderr,"storage_check.c line %d\n",storage_error);
    CHECK(!storage_error);
    for (int side=0;side<2;side++) {
        Ov002CardWord card={.id=4350,.player=side};
        Ov002Player *player=&gOv002_Duel.players[side];
        CHECK((uintptr_t)&card>UINT32_MAX);
        Ov002_AddToExtraDeck(side,&card);
        Ov002_PutOnBottomOfDeck(side,&card);
        CHECK(player->deckCount==1 && player->extraCount==1);
        CHECK(!memcmp(player->deck,&card,sizeof card));
        CHECK(!memcmp(player->extra,&card,sizeof card));
    }
    memset(&gOv002_Duel,0,sizeof gOv002_Duel);
    check_draw_destinations();
    check_materials();
    check_targets();
    check_control_sample();
    check_video_layers();
    check_card_text_suite();
    check_requests();
    check_slot_layout();
    PcScriptSlot open = {0}, closed = {.flag0=1};
    unsigned command = 0xf0000000u;
    open.script = &command;
    BoardEffect slots[16] = { [0]={&open, 2}, [15]={&closed, 48} };
    pc_collect_effects(slots);
    CHECK(slots[0].script == &open && slots[0].id == 2);
    CHECK(!slots[15].script && !slots[15].id);
    open.script = NULL;
    pc_collect_effects(slots);
    CHECK(!slots[0].script && !slots[0].id);
    PcTrigger entries[2];
    u32 count = 0;
    CHECK(pc_insert_trigger(entries, 2, &count, 0, 0xfffe18ec, 511, 9) == PC_INSERTED);
    CHECK(entries[0].copy_bits == 0x7fc0 && entries[0].location == 0x7ffd);
    CHECK(pc_insert_trigger(entries, 2, &count, 0, 0xfffe18ec, 511, 8) == PC_DUPLICATE);
    CHECK(count == 1 && entries[0].value == 9);
    CHECK(pc_insert_trigger(entries, 2, &count, 1, 0xfffe18ec, 511, 7) == PC_INSERTED);
#ifndef GX_ORDINARY_ONLY
    CHECK(pc_insert_trigger(entries, 2, &count, 0, 0x131a, 54, 0) == PC_FULL);
#endif
    CHECK(count == 2 && entries[1].value == 7);
#ifndef GX_ORDINARY_ONLY
    PcTrigger pool[48] = {0};
    for (unsigned i = 0; i < 17; ++i) pool[i].id = i + 1;
    u32 pending = 17, secondary = 0;
    int active = 0, step = 4;
    CHECK(pc_promote_triggers(pool, &pending, &secondary, &active, &step));
    CHECK(pending == 2 && secondary == 16 && active && step == 0);
    CHECK(pool[47].id == 16 && pool[0].id == 16 && pool[1].id == 17);
    CHECK(pc_promote_triggers(pool, &pending, &secondary, &active, &step));
    CHECK(!pending && secondary == 2 && pool[33].id == 17);
#endif
    check_board_message();
    check_activation();
    check_keys();
    check_selection(0);
    check_selection(1);
    check_record_boundaries(0);
    check_record_boundaries(1);
    check_queries(0);
    check_queries(1);
    check_reactions(0);
    check_reactions(1);
    check_prompt();
    for (unsigned mode=0; mode<=3; ++mode) {
        CHECK(pc_offer_message(2, mode));
        CHECK(pc_offer_message(3, mode) == (mode >= 3));
        CHECK(pc_offer_message(0, mode) == (mode >= 2));
        CHECK(pc_offer_message(1, mode) == (mode >= 2));
    }
    check_transfers();
    check_affine();
    puts("PC x64 input, selection, hands, effects and reactions, both players, original readers OK");
    return 0;
}
