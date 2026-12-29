#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
extern int gOv002_Duel_DeckCount[],gOv002_Duel_GraveCount[],gOv002_Duel_ExtraCount[],gOv002_Duel_RemovedCounts[];
extern void Ov002_AddToCardList(int,int,int);
extern int Ov002_GetAreaViewMask(int,int);
extern int Ov002_ListCards(int,int,int);
extern int Ov002_CountListableCards(int,int,int);
extern CardListFunction Ov002_ListCardsForEntireSelectedArea;
#include <stdlib.h>
extern int gOv002_PlayerTypes[];
extern void Ov002_ClearDuelBytes(void *,int);
#define Ov002_AiChooseOneListCard(...) abort()
#define Ov002_AiChooseListCards(...) abort()
#define Ov002_AiChooseListCardsWithAdjustedLimit(...) abort()
#define Ov002_AiChooseDeclaredCardId(...) abort()
static int screens;
static void Ov002_StartScreenCommand(int op,int p,int phase,int flags){
    assert(op==0x32 && !flags && gOv002_CardList.player==p && gOv002_CardList.phase==phase);
    screens++;
}
/* SOURCES */
#define d gOv002_Duel
static int opened;
void record_open(int p,int phase,int card,int area){
    assert(p==d.selectedPlayer && phase==area-11 && card==-1 && (unsigned)area<32);
    gOv002_PlayerTypes[p]=0;
    screens=0;
    Ov002_OpenCardList(p,phase,card,area);
    assert(screens==1 && !gOv002_CardList.index);
    opened=gOv002_CardList.count;
}
static void reset_list(int n){
    gOv002_CardList.count=n;memset(gOv002_CardListCards,0xcd,1024);memset(gOv002_CardListAreas,0xce,512);
}
static void snapshot(unsigned char *buf){
    memcpy(buf,gOv002_CardListCards,1024);memcpy(buf+1024,gOv002_CardListAreas,512);
}
int main(void){
    int selected=0,total=0;
    for(unsigned key=0;key<=65535;key++){
        int i=Ov002_FindCardListHandlerIndex(key);
        assert((i>=0 && gOv002_CardListHandlers[i].function==Ov002_ListCardsForEntireSelectedArea)==(key==65535));
    }
    for(int mask=0;mask<8192;mask++){
        Sel menu={0};Ov002_BuildActionMenu(&menu,mask);
        int found=0;for(int j=0;j<3;j++)found|=menu.slots[j]==1;
        assert(found==!!(mask&2));
    }
    for(int p=0;p<2;p++)for(int k=12;k<=15;k++){
        Ov002Player *r=&d.players[p];
        Ov002CardWord *area[]={r->extra,r->deck,r->grave,r->removed};
        unsigned cap[]={30,80,110,110};
        u32 *count[]={&r->extraCount,&r->deckCount,&r->graveCount,&r->removedCount};
        int j=k-12;*(int*)((char*)&d+0x1d04)=3;
        for(unsigned n=0;n<=cap[j];n++){
            *count[j]=n;
            if(n)area[j][n-1]=(Ov002CardWord){.id=4000+n,.player=p,.index=n};
            assert(Ov002_GetAreaViewMask(p,k)==(n?2:0));
            reset_list(255);d.selectedPlayer=p;d.selectedArea=k;d.selectedAction=1;d.selectionDone=1;
            perform();assert(!d.selectionDone && opened==(int)n && !memcmp(gOv002_CardListCards,area[j],4*n));
            selected++;
            for(int old=0;old<=255;old++){
                unsigned char a[1536],b[1536];
                reset_list(old);original(p,-1,k);int next=gOv002_CardList.count;snapshot(a);
                assert(next==(old+(int)n>255?255:old+(int)n));
                reset_list(old);int delta=Ov002_CountListableCards(p,65535,k);snapshot(b);
                assert(delta==next-old && gOv002_CardList.count==old && !memcmp(a,b,sizeof a));total++;
            }
        }
    }
    /* The source count is uninitialized outside the four piles.
     * Model the verified ARM loop directly, including the saturated write. */
    for(int p=0;p<2;p++)for(int k=0;k<32;k++){
        if(k>=12 && k<=15)continue;
        u32 word=0x5a000001u+2*k+p;
        u16 tag=k;
        unsigned char a[1536],b[1536];
        memcpy((unsigned char*)&d.players[p]+(k==11?0x120:0x30+20*k),&word,4);
        reset_list(255);snapshot(a);
        memset(a,0,512);memset(a+1024,0,256);
        if(p){memcpy(a,&word,4);memcpy(a+1024,&tag,2);}
        d.selectedPlayer=p;d.selectedArea=k;d.selectedAction=1;d.selectionDone=1;
        perform();snapshot(b);
        assert(!d.selectionDone && opened==p && !memcmp(a,b,sizeof a));selected++;
        for(int old=0;old<=255;old++){
            reset_list(old);snapshot(a);
            if(p){memcpy(a+4*old,&word,4);memcpy(a+1024+2*old,&tag,2);}
            int delta=Ov002_CountListableCards(p,65535,k);snapshot(b);
            assert(delta==(p && old<255) && gOv002_CardList.count==old && !memcmp(a,b,sizeof a));
            total++;
        }
    }
    printf("piles %d fresh %d accumulated\n",selected,total);
}
