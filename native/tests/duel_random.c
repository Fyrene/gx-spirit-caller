#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "duel_card_tables.h"
#include "build/duel-main-size.h"
extern unsigned char gSave[],gSharedState[],gSave_OwnedCardCounts[],gSharedState_DeckLanguages[],gSharedState_DeckNames[],gDuelDecks[];
#include "game/system_work.h"
extern unsigned Card_GetId(int),Save_IsGameCleared(void);
extern unsigned short Card_GetSortOrder(int);
extern unsigned char Card_GetOwnedCount(int);
extern int Card_GetDeckLimit(int),Card_IsFusion(int),Card_IsToken(int),duel_live_bytes(unsigned);
extern void Runtime_SetRandomSeed(unsigned);
extern int rand(void);
typedef struct { unsigned n,side,fusion; unsigned short cards[80],reserve[15],special[31]; } Deck;
extern void Deck_MakeRandom(Deck *,unsigned);
#define VERIFY(x) do { if(!(x)){fprintf(stderr,"deck RNG failure line %d\n",__LINE__);return 0;} }while(0)
int check_random_decks(void) {
    int before=duel_live_bytes(0);
    VERIFY((uintptr_t)gDuelDecks-(uintptr_t)gSharedState==0xc4c);
    VERIFY((uintptr_t)gSharedState_DeckLanguages-(uintptr_t)gSharedState==0xc02);
    VERIFY((uintptr_t)gSharedState_DeckNames-(uintptr_t)gSharedState==0xc04);
    VERIFY((uintptr_t)GetSystemWork()-(uintptr_t)gSave==12);
    VERIFY((uintptr_t)gSave_OwnedCardCounts-(uintptr_t)gSave==0xc74);
    for(unsigned i=0;i<1460;i++) {
        unsigned id=Card_GetId(i);
        VERIFY(id==(gCardData->properties[i][0]&8191u));
        if(i)VERIFY(Card_GetSortOrder(id)==gCardData->sort[Card_GetIndex(id)]);
    }
    unsigned s=0xfec01934;
    Runtime_SetRandomSeed(s);
    for(int j=0;j<256;j++) {
        s=s*0x41c64e6du+12345;
        VERIFY((unsigned)rand()==((s>>16)&32767));
    }
    /* Isolated save fixture. No writes to the player's save. */
    for(unsigned cleared=0;cleared<2;cleared++) {
        unsigned v=cleared<<15;
        memcpy(gSave+0x904,&v,sizeof v);
        VERIFY(Save_IsGameCleared()==cleared);
        memset(gSave+0xc74,cleared?0x33:0x11,730);
        for(unsigned i=0;i<16;i++) {
            Deck a={0},b={0};
            unsigned seed=i*0x20004001u;
            Deck_MakeRandom(&a,seed);
            Deck_MakeRandom(&b,seed);
            VERIFY(!memcmp(&a,&b,sizeof a) && a.n==40 && a.side==15 && a.fusion==15);
            unsigned banned=0;
            for(unsigned j=0;j<55;j++) {
                int id=j<40?a.cards[j]:a.reserve[j-40];
                VERIFY(!Card_IsFusion(id) && !Card_IsToken(id));
                unsigned copies=0;
                for(unsigned k=0;k<=j;k++)copies+=id==(k<40?a.cards[k]:a.reserve[k-40]);
                VERIFY(copies<=Card_GetOwnedCount(id));
                int limit=Card_GetDeckLimit(id);
                if(!limit)banned++; else VERIFY(copies<=(unsigned)limit);
            }
            VERIFY(banned<=cleared && duel_live_bytes(0)==before);
            for(unsigned j=0;j<a.fusion;j++)VERIFY(Card_IsFusion(a.special[j]));
        }
    }
    memset(gSave+0xc74,0,730);
    memset(gSave+0x904,0,4);
    puts("Scene and save aliases, 256 RNG steps, 32 paired random decks and card limits OK");
    return 1;
}
