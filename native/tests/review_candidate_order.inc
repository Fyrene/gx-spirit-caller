#undef NDEBUG
#include <setjmp.h>
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card_stats.h"
#include "card_list_storage.h"
struct Card { u32 id:13; u32 side:1; u32 slot:5; u32 rest:3; u32 kind:8; u32 tail:2; };
_Static_assert(sizeof(struct Card)==4 && offsetof(Ov002CardStats,attack)==20 &&
    offsetof(Ov002CardStats,defense)==24,"EUR offsets");
Ov002Duel data_ov002_022cf16c;
PcListState data_ov002_022cdc78;
_Alignas(8) Ov002CardWord data_ov002_022cdc88[256];
_Alignas(8) u16 data_ov002_022ce088[256];
#define N data_ov002_022cdc78.count
#define C data_ov002_022cdc88
static jmp_buf retry;
static int retry_only;
static int seed,draw,step,checking;
static int trace[32768][4];
static void record(int op,int a,int b,int c){
    int row[]={op,a,b,c};
    assert(step<32768);
    if(checking)assert(!memcmp(trace[step],row,sizeof row));
    else memcpy(trace[step],row,sizeof row);
    step++;
    if(retry_only && step==4096)longjmp(retry,1);
}
static int blocked(int i){
    assert(i>=0 && i<N);
    return seed==255 || (i!=seed%N && ((seed>>(i%8))&1));
}
static int first(void){
    for(int i=0;i<N;i++)if(!blocked(i))return i;
    return -1;
}
static int find(int id){
    for(int i=0;i<N;i++)if(!blocked(i) && C[i].id==id)return i;
    return -1;
}
static void stat_words(int s,int i,int *w){
    record(100,s,i,0);
    w[5]=seed%4*500+i*100;w[6]=seed%5*600-i*10;
}
void func_ov002_0227af30(int s,int i,Ov002CardStats *st){
    int w[11];
    stat_words(s,i,w);st->attack=w[5];st->defense=w[6];
}
/* SOURCE */
static int decision(int (*fn)(int,int,int),int side,int id){
    if(setjmp(retry))return -2;
    return fn(side,id,0);
}
int main(void){
    int ids[]={/* IDS */};
    int cases=0;
    for(int side=0;side<2;side++)for(seed=0;seed<256;seed++){
        int n=(int[]){0,1,2,5,8,16,32,256}[seed%8];
        N=n;
        data_ov002_022cf16c.turnPlayer=(seed>>3)&1;
        data_ov002_022cf16c.phase=seed%6;
        Ov002Player *r=&data_ov002_022cf16c.players[side];
        r->handCount=seed%9;
        for(int i=0;i<8;i++)r->hand[i].id=0x1000+i;
        for(int i=0;i<n;i++){
            C[i].player=(i+seed)&1;C[i].index=i;
            data_ov002_022ce088[i]=11+(i+seed)%5;
        }
        data_ov002_022cd524.value=seed;
        for(int card=0;card<8192;card++){
            if(seed>7 && card>=(int)(sizeof ids/sizeof *ids))break;
            int id=seed>7?ids[card]:card;
            /* These two handlers retry until an eligible candidate exists. */
            retry_only=seed==255 && (id==0x132f || id==0x13ed);
            for(int i=0;i<n;i++)C[i].id=i==0?id:ids[(i+seed+card)%(sizeof ids/sizeof *ids)];
            checking=0;step=0;draw=seed;
            int a=decision(eur,side,id),length=step;
            checking=1;step=0;draw=seed;
            int b=decision(func_ov002_0227f03c,side,id);
            assert(a==b && length==step);
            if(retry_only)assert(a==-2);
            cases++;
        }
    }
    printf("candidate decisions %d\n",cases);
}
