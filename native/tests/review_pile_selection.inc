#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
extern int data_ov002_022cf17c[],data_ov002_022cf180[],data_ov002_022cf184[],data_ov002_022cf188[];
extern void Ov002_AddToCardList(int,int,int);
extern int func_ov002_022591e4(int,int);
extern int Ov002_ListCards(int,int,int);
extern int Ov002_CountListableCards(int,int,int);
extern CardListFunction func_ov002_02253390;
/* SOURCES */
#define d data_ov002_022cf16c
static int opened;
void record_open(int p,int phase,int card,int area){
    assert(p==d.selectedPlayer && phase==area-11 && card==-1 && (unsigned)(area-12)<4);
    opened=Ov002_ListCards(p,card,area);
}
static void reset_list(int n){
    data_ov002_022cdc78.count=n;memset(data_ov002_022cdc88,0xcd,1024);memset(data_ov002_022ce088,0xce,512);
}
static void snapshot(unsigned char *buf){
    memcpy(buf,data_ov002_022cdc88,1024);memcpy(buf+1024,data_ov002_022ce088,512);
}
int main(void){
    int selected=0,total=0;
    for(unsigned key=0;key<=65535;key++){
        int i=func_ov002_02253638(key);
        assert((i>=0 && data_ov002_022cad34[i].function==func_ov002_02253390)==(key==65535));
    }
    for(int mask=0;mask<8192;mask++){
        Sel menu={0};func_ov002_022ae744(&menu,mask);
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
            assert(func_ov002_022591e4(p,k)==(n?2:0));
            reset_list(255);d.selectedPlayer=p;d.selectedArea=k;d.selectedAction=1;d.selectionDone=1;
            perform();assert(!d.selectionDone && opened==(int)n && !memcmp(data_ov002_022cdc88,area[j],4*n));
            selected++;
            for(int old=0;old<=255;old++){
                unsigned char a[1536],b[1536];
                reset_list(old);original(p,-1,k);int next=data_ov002_022cdc78.count;snapshot(a);
                assert(next==(old+(int)n>255?255:old+(int)n));
                reset_list(old);int delta=Ov002_CountListableCards(p,65535,k);snapshot(b);
                assert(delta==next-old && data_ov002_022cdc78.count==old && !memcmp(a,b,sizeof a));total++;
            }
        }
    }
    printf("piles %d fresh %d accumulated\n",selected,total);
}
