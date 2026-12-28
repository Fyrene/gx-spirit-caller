/* Independent live owners. Only open a read-only private test device. */
#include "deck/game/ov006_core.h"
#include "save/game_save.h"
#include "story_scene.h"
#include "card.h"
#include "card_storage.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"tables:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern void MonsterPicture_SetWork(void **), MonsterPicture_LoadIndex(void), MonsterPicture_FreeIndex(void);
extern void PackText_SetWork(PcPackTables *), PackText_Load(int), PackText_Free(void);
extern DuelCardTables *gCardData;
extern void pc_janken_card_work(void);

static int tables(void) {
    static DuelCardTables cards[3];
    static PcPackTables packs[3];
    static void *images[3];
    static unsigned char mini[7368];
    DuelCardTables empty={0};
    PcPackTables blank={0};
    int before=duel_live_bytes(0);
    for (int i=0;i<3;i++) {
        memset(cards,0xa5,sizeof cards);
        memset(packs,0xa6,sizeof packs);
        for (int j=0;j<3;j++) images[j]=cards+j;
        pc_bind_card_tables(cards+i);
        CHECK(gCardData==cards+i && !memcmp(gCardData,&empty,sizeof empty));
        PackText_SetWork(packs+i);
        CHECK(!memcmp(packs+i,&blank,sizeof blank));
        MonsterPicture_SetWork(images+i);
        CHECK(!images[i]);
        MonsterPicture_FreeIndex();
        for (int n=0;n<3;n++) {
            MonsterPicture_LoadIndex();
            CHECK(images[i] && duel_block_length(images[i])==sizeof mini);
            if (!i && !n) memcpy(mini,images[i],sizeof mini);
            CHECK(!memcmp(images[i],mini,sizeof mini));
            for (int j=0;j<3;j++) if (i!=j) {
                CHECK(images[j]==cards+j);
                for (unsigned k=0;k<sizeof empty;k++) CHECK(((unsigned char *)(cards+j))[k]==0xa5);
                for (unsigned k=0;k<sizeof blank;k++) CHECK(((unsigned char *)(packs+j))[k]==0xa6);
            }
        }
        MonsterPicture_FreeIndex();
        MonsterPicture_FreeIndex();
        CHECK(!images[i] && duel_live_bytes(0)==before);
    }
    pc_janken_card_work();
    CHECK(gCardData && !memcmp(gCardData,&empty,sizeof empty));
    DuelCardTables *p=gCardData;
    p->language=3;
    pc_janken_card_work();
    CHECK(gCardData==p && !memcmp(p,&empty,sizeof empty));
    return 0;
}

typedef int (*StoreFn)(CardStore *);
/* Serialize the three raw YDC sections at the EUR Deck_Load offsets.
 * Check the final record and all four lists independently of their sort order. */
_Static_assert(sizeof(Deck)==0x124 && offsetof(Deck,deckCount)==0x1c &&
               offsetof(Deck,deck)==0x28 && offsetof(Deck,side)==0xc8 &&
               offsetof(Deck,fusion)==0xe6,"EUR deck");
static int tune_records(const CardStore *s,int lang){
    unsigned char amounts[4][7040]={{0}};
    const CardEntry *lists[]={s->trunk,s->deckCards,s->sideCards,s->fusionCards};
    const int kind[]={LIST_DECK,LIST_FUSION,LIST_SIDE},capacity[]={80,31,15};
    const int count_at[]={0,8,4},data_at[]={12,202,172};
    const char *path[]={"/deck/SS9801.ydc","/deck/SS9802.ydc"};
    for(int file=0;file<2;file++){
        unsigned char record[264]={0};
        unsigned char *src=duel_try_load(path[file],4,0);
        CHECK(src);
        unsigned size=file?184:118,at=8;
        CHECK(duel_block_length(src)==size);
        for(int i=0;i<3;i++){
            CHECK(at+2<=size);
            int n=src[at]+256*src[at+1];
            at+=2;
            CHECK(n<=capacity[i] && at+2*n<=size);
            record[count_at[i]]=n;
            memcpy(record+data_at[i],src+at,2*n);
            for(int j=0;j<n;j++,at+=2){
                int card=src[at]+256*src[at+1];
                CHECK(card>0 && card<7040);
                amounts[file?LIST_TRUNK:kind[i]][card]++;
            }
        }
        CHECK(at==size);
        if(file) CHECK(!memcmp(record,(const unsigned char *)&s->deck+28,sizeof record));
        duel_free(src);
    }
    CHECK(s->deck.language==lang);
    for(int l=0;l<4;l++){
        CHECK(s->counts[l]<=(l?LIST_SIZE:TRUNK_SIZE));
        unsigned total=0;
        for(int j=0;j<s->counts[l];j++){
            CardEntry entry=lists[l][j];
            CHECK(entry.id<7040 && entry.amount && amounts[l][entry.id]==entry.amount);
            total+=entry.amount;
            amounts[l][entry.id]=0;
        }
        CHECK(total==s->amounts[l]);
        for(int j=0;j<7040;j++) CHECK(!amounts[l][j]);
    }
    return 0;
}

#include "review_deck_dialogs.inc"
static int stores(const char *oracle) {
    unsigned char reference[0xca88];
    FILE *f=fopen(oracle,"rb");
    CHECK(f && fread(reference,1,sizeof reference,f)==sizeof reference && fgetc(f)==EOF && !fclose(f));
    int compared=0,original=gSave.language;
    static const StoreFn stages[][2]={
        {Ov006_InitStoreForDeckEdit,Ov006_FinishStoreForDeckEdit},
        {Ov006_InitStoreForDeckTune,Ov006_FinishStoreForDeckTune},
        {Ov006_InitStoreForLimitList,Ov006_FinishStoreForLimitList},
        {Ov006_InitStoreForRecipes,Ov006_FinishStoreForRecipes},
        {Ov006_InitStoreForRecipes,Ov006_FinishStoreForRecipes}
    };
    static DuelCardTables cards[5];
    static PcPackTables packs;
    static unsigned char before[PC_BACKUP_SIZE],after[PC_BACKUP_SIZE];
    CHECK(pc_backup_read(0,before,sizeof before));
    for (int lang=1;lang<=5;lang++) for (int i=0;i<5;i++) {
        CHECK(Save_Read());
        gSave.language=lang;
        pc_bind_card_tables(&cards[i]);
        CardData_Load(lang);
        GameText_Load(lang);
        if (i==4) {
            PackText_SetWork(&packs);
            PackText_Load(lang);
            CHECK(packs.names && packs.offsets && packs.descriptions);
        }
        CHECK(gCardData==&cards[i] && cards[i].language==lang && cards[i].names && cards[i].text);
        CardStore *s=&gOv006_CardStore;
        CHECK(stages[i][0](s));
        if (i==0 && lang==original) {
            CHECK(!memcmp(reference,s,offsetof(CardStore,shownKind)));
            compared++;
        }
        if (i==1) {
            CHECK(!tune_records(s,lang));
            CHECK(!solo_dialogs(lang));
            const char *label=GameText_Get(1158);
            CHECK(label && !strchr(label,'%') && !strcmp(label,s->deck.name));
            CHECK(s->amounts[LIST_DECK]==43 && s->amounts[LIST_TRUNK]==85);
        }
        if (i==2) CHECK(s->amounts[LIST_TRUNK]==95 && s->counts[LIST_TRUNK]==95);
        if (i>=3) CHECK(!s->counts[LIST_TRUNK] && !s->amounts[LIST_TRUNK]);
        for (int j=0;j<LISTS;j++) CHECK(s->amounts[j]==s->firstAmounts[j]);
        if (i<2) CHECK(s->amounts[LIST_DECK]>0);
        if (i>=3) CHECK(s->ownCount>0);
        CHECK(stages[i][1](s));
        if (i==4) PackText_Free();
        GameText_Free();
        CardData_Free();
        CHECK(!cards[i].names && !cards[i].text);
        CHECK(pc_backup_read(0,after,sizeof after) && !memcmp(before,after,sizeof after));
    }
    CHECK(compared==1);
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==4 && card_open_eur(argv[1]) && pc_backup_open_readonly(argv[2]));
    CHECK(duel_script_data_load("pc-scripts.bin"));
    CHECK(Save_CheckBackup() && Save_Read() && !tables() && !stores(argv[3]));
    CHECK(pc_backup_close());
    puts("3 independent card/pack/image owners, 9 loads and 25 read-only store cycles OK");
    return 0;
}
