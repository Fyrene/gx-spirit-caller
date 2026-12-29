#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "duel_card_tables.h"

extern unsigned char gSave[],gSharedState[],gDuelDecks[],gSharedState_DeckNames[];
extern int Duel_RunScene(void),scene_request_matches(int,int,int,unsigned),duel_live_bytes(unsigned);
extern int Link_GetKind(void);
extern int gLinkKind;
#define REQUIRE(x) do { if(!(x)) {fprintf(stderr,"scene failure line %d\n",__LINE__);return 0;} }while(0)
static void field(int off,unsigned value) {memcpy(gSharedState+off,&value,4);}
static unsigned read_field(int off) {unsigned v;memcpy(&v,gSharedState+off,4);return v;}
int check_duel_entry(void) {
    for(int i=0;i<=3;i++) {
        gLinkKind=i;
        REQUIRE(Link_GetKind()==(i<3?i:0));
    }
    gLinkKind=0;
    /* Only scene inputs. No game state or payload imported from a capture. */
    for(int mode=2;mode>=1;mode--) {
        memset(gSharedState,0,0xe70);
        memset(gSave,0,0x1b0c);
        field(0xb64,52);
        field(0xb84,21);
        field(0xbc0,69);
        field(0xbc8,123);
        field(0xc44,1);
        field(0xc48,mode);
        REQUIRE(Duel_RunScene()==0);
        /* CardData was owned by the original function's stack frame. */
        gCardData=NULL;
        REQUIRE(duel_live_bytes(0)==0);
        REQUIRE(read_field(0xba4)==3 && read_field(0xd54)==64);
        if(mode==2) {
            REQUIRE(read_field(0xba0)==2 && scene_request_matches(3,1,3,0x021ca1fc));
            FILE *f=fopen("build/deck-check.bin","rb");
            REQUIRE(f);
            unsigned row[69];
            do { REQUIRE(fread(row,sizeof row,1,f)==1); } while(row[0]!=123);
            REQUIRE(!memcmp(gDuelDecks+264,row+3,264) && !fclose(f));
            f=fopen("build/GAME_Text_F.bin","rb");
            REQUIRE(f && fseek(f,row[2],SEEK_SET)==0);
            char name[26];
            REQUIRE(fread(name,1,sizeof name,f)==sizeof name && !fclose(f));
            REQUIRE(!strcmp(name,(char *)gSharedState_DeckNames+26));
        } else {
            REQUIRE(read_field(0xba0)==3 && scene_request_matches(2,-1,2,0x0229ad88));
        }
    }
    puts("Original Duel_RunScene requests Janken for mode 2 and the duel for mode 1 OK");
    return 1;
}
