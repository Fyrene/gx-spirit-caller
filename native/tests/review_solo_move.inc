#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/deck/Ov006_MoveSelectedCard.c"
#include "../src/overlay006/Ov006_GetSelectedIndex.c"
/* EUR */
CardStore gOv006_CardStore;
static int frame, copies, amount;
typedef struct { int n, v[48]; } Trace;
static Trace trace;
static void record(CardStore *s,int kind,int a,int b,int c,int d) {
    assert(s==&gOv006_CardStore && trace.n<=43);
    int args[]={kind,a,b,c,d};
    memcpy(trace.v+trace.n,args,sizeof args);
    trace.n+=5;
}
u16 Ov006_GetShownCard(CardStore *s,int l,int i,int p) {
    record(s,1,l,i,p,0); return 42;
}
int Card_GetFrame(int id) { assert(id==42); return frame; }
int Ov006_GetShownAmount(CardStore *s,int l,int i,int p) {
    record(s,2,l,i,p,0); return amount;
}
int Ov006_CountSameCards(CardStore *s,int l,int id,int *found) {
    assert(!found); record(s,3,l,id,0,0);
    return copies/3+(l<=copies%3);
}
int Ov006_MoveAndShowCards(CardStore *s,int to,int from,int id,int n) {
    record(s,4,to,from,id,n); return 1;
}
int main(void) {
    int modes[]={PAGE_DECK_EDIT,PAGE_DECK_TUNE,PAGE_SIDE_EXCHANGE};
    int limits[]={0,MAX_DECK,MAX_SIDE,MAX_FUSION};
    int counts[]={0,1,2,4,5,6,40,41,42,50,51,61};
    int n=0;
    for(int m=0;m<3;m++)
    for(int to=0;to<=LIST_FUSION;to++)
    for(int from=0;from<LISTS;from++)
    for(int related=0;related<=1;related++)
    for(int pic=0;pic<=1;pic++)
    for(int k=0;k<12;k++)
    for(int pos=0;pos<3;pos++)
    for(int full=-1;full<=1;full++)
    for(int fusion=0;fusion<=1;fusion++)
    for(copies=0;copies<=4;copies++)
    for(amount=1;amount<=2;amount++){
        static ListPage a,b;
        memset(&a,0,sizeof a);
        a.mode=modes[m]; a.list=related?LIST_RELATED:from;
        int count=counts[k], cols=pic?LIST_COLUMNS:1;
        int idx=count>pos?count-1-pos:0;
        ListView *v=&a.views[from];
        v->pictures=pic; v->count=count; v->rows=(count+cols-1)/cols;
        int rows=from==LIST_RELATED?RELATED_ROWS:LIST_ROWS;
        v->scrolls=v->rows>rows;
        v->first=v->scrolls?v->rows-rows:0;
        v->row=idx/cols-v->first; v->column=idx%cols;
        if(related) a.views[LIST_RELATED]=*v;
        frame=fusion?FRAME_FUSION:0;
        gOv006_CardStore.amounts[to]=to?(m==2?LIST_SIZE:limits[to])+full:0;
        memcpy(&b,&a,sizeof a);
        memset(&trace,0,sizeof trace);
        int r=eur_move(&a,to,from);
        Trace expected=trace;
        memset(&trace,0,sizeof trace);
        assert(Ov006_MoveSelectedCard(&b,to,from)==r);
        assert(!memcmp(&expected,&trace,sizeof trace) && !memcmp(&a,&b,sizeof a));
        n++;
    }
    /* Independent cursors. EUR lookup at -1 is now an internal read on PC. */
    static ListPage stale,port;
    stale.mode=PAGE_DECK_EDIT; stale.list=LIST_RELATED;
    stale.views[LIST_RELATED].count=1;
    port=stale; trace.n=0;
    assert(eur_move(&stale,LIST_TRUNK,LIST_DECK)==1);
    assert(trace.n==15 && trace.v[5]==2 && trace.v[7]==-1);
    Trace expected=trace;
    trace.n=0;
    assert(Ov006_MoveSelectedCard(&port,LIST_TRUNK,LIST_DECK)==1 && trace.n==10);
    assert(!memcmp(trace.v,expected.v,5*sizeof(int)));
    assert(!memcmp(trace.v+5,expected.v+10,5*sizeof(int)) && !memcmp(&port,&stale,sizeof port));
    printf("%d solo move pairs\n",n);
}
