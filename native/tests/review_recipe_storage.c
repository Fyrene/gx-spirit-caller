/* Only newly created test images are writable. No default paths. */
#include "deck/game/ov006_core.h"
#include "save/game_save.h"
#include "story_scene.h"
#include "card.h"
#include "card_storage.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
static unsigned char expected[PC_BACKUP_SIZE],actual[PC_BACKUP_SIZE];
static CardStore store;
static Deck saved[50];
static int shared(void) {
    unsigned char *p=(unsigned char *)&gSharedState;
    unsigned char before[sizeof gSharedState],model[sizeof gSharedState];
    memcpy(before,p,sizeof before);
    memcpy(model,p,sizeof model);
    /* 02104cae, 02104cb0 and 02104cf8 relative to 021040ac. */
    for (int n=0;n<=24;n++) for (int side=0;side<2;side++) {
        Deck d;
        memset(&d,0xaa,sizeof d);
        d.language=side+3;
        memset(d.name,'A'+side,n);
        d.name[n]=0;
        for (int i=0;i<0x108;i++) ((unsigned char *)&d)[28+i]=i+side*91+n;
        Duel_SetDeck(side,&d);
        model[0xc02+side]=side+3;
        memcpy(model+0xc04+side*26,d.name,n+1);
        memcpy(model+0xc4c+side*0x108,(unsigned char *)&d+28,0x108);
        CHECK(!memcmp(p,model,sizeof model));
        Deck result;
        memset(&result,0xaa,sizeof result);
        Duel_GetDeck(side,&result);
        CHECK(!memcmp(&result,&d,sizeof d));
    }
    memcpy(p,before,sizeof before);
    return 0;
}
static int same(void) {
    return pc_backup_read(0,actual,sizeof actual) && !memcmp(expected,actual,sizeof actual);
}
static int write_all(const char *source,const char *copy,const char *reference) {
    CHECK(pc_copy_campaign(source,copy));
    FILE *f=fopen(reference,"rb");
    CHECK(f && fread(expected,1,sizeof expected,f)==sizeof expected && fgetc(f)==EOF && !fclose(f));
    CHECK(same());
    CHECK(Ov006_InitStoreForRecipes(&store) && store.ownCount==3);
    CHECK(Ov006_ShowRecipe(&store,RECIPE_DECK,0));
    CHECK(!memcmp(&store.deck,(unsigned char *)&gSave+0xb00,sizeof(Deck)));
    CHECK(Ov006_LoadRecipeIntoDeck(&store,RECIPE_DECK,0));
    CHECK(!memcmp(&store.deck,(unsigned char *)&gSave+0xb00,sizeof(Deck)));
    for (int n=0;n<50;n++) {
        int i=n*17%50;
        Deck *d=saved+i;
        snprintf(store.deck.name,sizeof store.deck.name,"Test %02d",i);
        store.deck.language=1+i%5;
        CHECK(Ov006_SaveRecipe(&store,i) && Recipe_IsAvailable(RECIPE_OWN,i));
        CHECK(Ov006_HasRecipe(&store,RECIPE_OWN,i,0) && store.ownPercents[i]==100);
        *d=store.ownRecipes[i];
        CHECK(!memcmp(d,&store.packed,sizeof *d) && !strcmp(d->name,store.deck.name));
        CHECK(d->deckCount==40 && d->language==1+i%5);
        unsigned pos=0x10000+i*512;
        unsigned hdr[]={0x59475243,Save_GetChecksum((unsigned char *)d,sizeof *d)};
        memcpy(expected+pos,hdr,8);
        memcpy(expected+pos+8,d,292);
        CHECK(same());
    }
    CHECK(Ov006_FinishStoreForRecipes(&store));
    CHECK(!Recipe_Save(RECIPE_OWN,50,saved) && !Recipe_Delete(RECIPE_OWN,-1) && same());
    CHECK(pc_backup_close() && pc_backup_open_readonly(copy) && Save_CheckBackup() && Save_Read());
    CHECK(Ov006_InitStoreForRecipes(&store) && store.ownCount==50);
    for (int i=0;i<50;i++) {
        CHECK(Recipe_IsAvailable(RECIPE_OWN,i) && Ov006_HasRecipe(&store,RECIPE_OWN,i,0));
        CHECK(!memcmp(store.ownRecipes+i,saved+i,sizeof(Deck)) && store.ownPercents[i]==100);
    }
    CHECK(!Ov006_DeleteRecipe(&store,31) && Ov006_HasRecipe(&store,RECIPE_OWN,31,0));
    CHECK(!Ov006_SaveRecipe(&store,32) && !memcmp(store.ownRecipes+32,saved+32,sizeof(Deck)));
    CHECK(same() && Ov006_FinishStoreForRecipes(&store) && pc_backup_close());
    return 0;
}
static int erase_all(const char *source,const char *copy) {
    CHECK(pc_copy_campaign(source,copy) && same());
    CHECK(Ov006_InitStoreForRecipes(&store));
    for (int n=0;n<50;n++) {
        int i=n*31%50;
        CHECK(Ov006_DeleteRecipe(&store,i) && !Recipe_IsAvailable(RECIPE_OWN,i));
        CHECK(!Ov006_HasRecipe(&store,RECIPE_OWN,i,0) && !store.ownPercents[i]);
        memset(expected+0x10000+i*512,0,4);
        CHECK(same());
    }
    CHECK(Ov006_FinishStoreForRecipes(&store) && pc_backup_close());
    CHECK(pc_backup_open_readonly(copy) && Save_CheckBackup() && Save_Read());
    for (int i=0;i<50;i++) CHECK(!Recipe_IsAvailable(RECIPE_OWN,i));
    CHECK(same() && pc_backup_close());
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==6 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!shared() && !write_all(argv[2],argv[4],argv[3]) && !erase_all(argv[4],argv[5]));
    CardData_Free();
    puts("50 deck round trips, DS repair, 50 writes and 50 erasures with complete device comparisons");
    return 0;
}
