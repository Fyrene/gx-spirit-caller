#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include "deck/game/ov006_core.h"
#include "card.h"
#include "resources.h"
#include "card_storage.h"
extern int pc_deck_load_tables(void);
static jmp_buf stop;
static int moves,lookup;
static int observe(CardStore *s,int list,int index,int pics){
    lookup=index;
    if(index<0)longjmp(stop,1);
    return Ov006_GetShownAmount(s,list,index,pics);
}
#define Ov006_GetShownAmount observe
#define Ov006_MoveAndShowCards(s,to,from,card,n) (moves++)
#define MAX_COPIES 3
/* MOVES */
static int attempt(ListPage *p,int native){
    moves=0;lookup=-2;
    if(setjmp(stop))return -1;
    return (native?pc_move:eur_move)(p,p->request.a,p->request.b);
}
static void check(int card,int filtered,int mode,int dest){
    static ListPage state;
    ListPage *page=&state;
    memset(page,0,sizeof *page);
    CardStore *s=&gOv006_CardStore;
    memset(gOv006_Filters,255,sizeof gOv006_Filters);
    page->mode=mode;
    page->list=LIST_TRUNK;
    page->views[LIST_TRUNK].pictures=1;
    for(int l=0;l<=LIST_FUSION;l++)s->counts[l]=s->amounts[l]=0;
    s->counts[0]=s->amounts[0]=s->counts[dest]=s->amounts[dest]=1;
    s->trunk[0].id=card;s->trunk[0].amount=1;
    GetList(s,dest)[0]=s->trunk[0];
    if(filtered)Ov006_SetFilter(s,LIST_TRUNK,FILTER_FRAME,FRAME_TRAP);
    assert(Ov006_RebuildList(s,LIST_TRUNK));
    Ov006_SelectIndex(page,LIST_TRUNK,0);
    Ov006_UpdateListView(page);
    assert(Ov006_GetSelectedIndex(page,LIST_TRUNK)==(filtered?-1:0));
    page->list=dest;
    page->views[dest].pictures=1;
    assert(Ov006_RebuildList(s,dest));
    assert(s->copyCounts[dest]==1);
    Ov006_UpdateListView(page);
    Touched touched,dropped;
    assert(Ov006_FindTouchedInList(page,40,175,1,0,&touched));
    assert(touched.kind==TOUCH_COPY && touched.a==LIST_TRUNK && touched.b==card);
    /* DRAG */
    assert(Ov006_FindTouchedInList(page,100,80,0,1,&dropped));
    assert(dropped.kind==TOUCH_LIST);
    /* DROP */
    assert(page->request.a==dest && page->request.b==LIST_TRUNK);
    static ListPage clone;clone=*page;
    int a=attempt(page,0);
    if(filtered){
        assert(a==-1 && lookup==-1 && !moves);
        assert(!attempt(&clone,1) && lookup==-2 && !moves);
    }else{
        assert(a==1 && lookup==0 && moves==1);
        assert(attempt(&clone,1)==1 && lookup==0 && moves==1);
        assert(!memcmp(page,&clone,sizeof clone));
    }
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    gSave.language=1;pc_bind_card_tables(&cards);CardData_Load(1);assert(pc_deck_load_tables());
    int n=0;
    for(int id=4007;id<7000 && n<32;id++)if(Card_GetFrame(id)==FRAME_SPELL){
        for(int d=LIST_DECK;d<=LIST_SIDE;d++)for(int f=0;f<=1;f++){
            check(id,f,PAGE_DECK_EDIT,d);check(id,f,PAGE_DECK_TUNE,d);
        }
        n++;
    }
    assert(n==32);printf("%d filtered stops and %d matching controls\n",n*4,n*4);
}
