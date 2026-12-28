/* Exercise the four name transfers at the overlay 5/6 boundary. */
#include "deck/game/ov006_core.h"
extern char *review_name_buffer(int recipe);
extern void review_name_accept(int accept);
#include "card_storage.h"
#include "card.h"
#include "save/game_save.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Ov006_OpenDeckNameEntry(void),Ov006_CloseDeckNameEntry(void);
extern int Ov006_OpenRecipeNameEntry(void),Ov006_CloseRecipeNameEntry(void);
extern int pc_deck_editor_step(void);
extern void pc_reset_deck_editor(void),Text_FreeFonts(void);
_Static_assert(sizeof(Deck)==0x124 && offsetof(Deck,name)==1 &&
               sizeof(((Deck *)0)->name)==25 && offsetof(Deck,deckCount)==28,"name record");

static int transfers(int recipe){
    CardStore *s=&gOv006_CardStore;
    Deck *record=recipe?&s->ownRecipes[0]:&s->deck;
    Deck *neighbor=&s->ownRecipes[1];
    Deck sentinel;
    memset(&sentinel,0x55,sizeof sentinel);
    *neighbor=sentinel;
    char *source;
    for(int n=0;n<=24;n++) for(int accept=0;accept<2;accept++){
        *record=(Deck){.language=1,.deckCount=40,.sideCount=2,.fusionCount=3};
        record->deck[39]=4507;
        record->fusion[30]=0x1234;
        record->pad1a[1]=0xa5;
        memset(record->name,'A',n);
        if(n==12) record->name[4]='%';
        Deck expected=*record;
        CHECK(recipe?Ov006_OpenRecipeNameEntry():Ov006_OpenDeckNameEntry());
        CHECK(pc_deck_editor_step()==(recipe?13:10));
        source=review_name_buffer(recipe);
        CHECK(source && !strcmp(source,record->name));
        for(int i=n;i<28;i++) CHECK(source[i]==0);
        memset(source,'B',n);
        if(n==12) source[5]='%';
        source[n]=0;
        review_name_accept(accept);
        if(accept){
            memset(expected.name,0,sizeof expected.name);
            memcpy(expected.name,source,n);
            expected.language=gSave.language;
        }
        CHECK(recipe?Ov006_CloseRecipeNameEntry():Ov006_CloseDeckNameEntry());
        CHECK(pc_deck_editor_step()==5 && !memcmp(record,&expected,sizeof expected));
        CHECK(!memcmp(neighbor,&sentinel,sizeof sentinel));
        if(recipe && accept && n){
            Deck loaded;
            CHECK(Recipe_Load(RECIPE_OWN,0,&loaded) && !memcmp(&loaded,&expected,sizeof loaded));
        }
    }
    record->language=LANGUAGE_JAPANESE;
    CHECK(recipe?Ov006_OpenRecipeNameEntry():Ov006_OpenDeckNameEntry());
    source=review_name_buffer(recipe);
    CHECK(source && source[0]==0);
    review_name_accept(0);
    CHECK(recipe?Ov006_CloseRecipeNameEntry():Ov006_CloseDeckNameEntry());
    CHECK(record->language==LANGUAGE_JAPANESE && record->name[23]=='B');
    return 0;
}
#include "review_recipe_rows.inc"
#include "review_drag.inc"
int main(int argc,char **argv){
    CHECK(argc==4 && card_open_eur(argv[1]));
    CHECK(pc_backup_create(argv[2]) && Save_CheckBackup());
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    pc_reset_deck_editor();
    CHECK(!recipe_rows());
    CHECK(!transfers(0) && !transfers(1));
    Text_FreeFonts();
    CHECK(!drag_rows(argv[3]));
    CHECK(pc_backup_close() && pc_backup_open_readonly(argv[2]) && Save_CheckBackup());
    Deck loaded;
    CHECK(Recipe_Load(RECIPE_OWN,0,&loaded) && loaded.language==3 && strlen(loaded.name)==24);
    CHECK(loaded.deck[39]==4507 && loaded.fusion[30]==0x1234 && loaded.pad1a[1]==0xa5);
    CHECK(pc_backup_close());
    puts("102 name round trips, 24 recipe reads and cold reopen");
    return 0;
}
