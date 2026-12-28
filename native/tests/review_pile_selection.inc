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
#include <stdlib.h>
extern int data_ov002_022cd744[];
extern void func_ov002_0229cd5c(void *,int);
#define func_ov002_022806a4(...) abort()
#define func_ov002_02280714(...) abort()
#define func_ov002_02280794(...) abort()
#define func_ov002_0228083c(...) abort()
static int screens;
static void func_ov002_0229ade0(int op,int p,int phase,int flags){
    assert(op==0x32 && !flags && data_ov002_022cdc78.player==p && data_ov002_022cdc78.phase==phase);
    screens++;
}
/* SOURCES */
#define d data_ov002_022cf16c
static int opened;
void record_open(int p,int phase,int card,int area){
    assert(p==d.selectedPlayer && phase==area-11 && card==-1 && (unsigned)area<32);
    data_ov002_022cd744[p]=0;
    screens=0;
    Ov002_OpenCardList(p,phase,card,area);
    assert(screens==1 && !data_ov002_022cdc78.index);
    opened=data_ov002_022cdc78.count;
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
            assert(delta==(p && old<255) && data_ov002_022cdc78.count==old && !memcmp(a,b,sizeof a));
            total++;
        }
    }
    printf("piles %d fresh %d accumulated\n",selected,total);
}
