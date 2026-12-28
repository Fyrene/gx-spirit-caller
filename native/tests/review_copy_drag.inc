#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "deck/game/ov006_core.h"
#include "card.h"
#include "resources.h"
#include "card_storage.h"
extern int pc_deck_load_tables(void);
static const int bases[LISTS][2]={
    {0x9998,0x9998},{0xb358,0xb558},{0xb958,0xbb58},{0xbf58,0xc158},{0xc458,0xc558}
};
static int eur_amount(CardStore *s,int list,int index,int pics){
    int offset=bases[list][!!pics]+4*index+2;
    assert(offset>=0 && (size_t)offset<offsetof(CardStore,readingIndex));
    return ((unsigned char *)s)[offset];
}
#define Ov006_GetShownAmount eur_amount
#define MAX_COPIES 3
/* EUR */
#undef Ov006_GetShownAmount
#undef MAX_COPIES
/* MOVES */
static void stale(void){
    static ListPage a,b;
    CardStore *s=&gOv006_CardStore;
    for(int l=0;l<LISTS;l++)for(int pic=0;pic<=1;pic++)for(int v=0;v<=255;v++){
        memset(s,0,sizeof *s);
        ((unsigned char *)s)[bases[l][pic]-2]=v;
        assert(preceding_amount(s,l,pic)==eur_amount(s,l,-1,pic));
    }
    for(int pic=0;pic<=1;pic++)for(int v=0;v<=255;v++){
        memset(&a,0,sizeof a);
        memset(s,0,sizeof *s);
        a.mode=PAGE_DECK_EDIT;a.list=LIST_RELATED;
        a.views[LIST_RELATED].count=1;
        s->relatedShown[0].id=4007;
        ListView *view=&a.views[LIST_DECK];
        view->pictures=pic;view->count=pic?LIST_COLUMNS*LIST_ROWS+1:LIST_ROWS+1;
        view->rows=LIST_ROWS+1;view->first=1;view->scrolls=1;
        view->row=LIST_ROWS;
        assert(Ov006_GetSelectedIndex(&a,LIST_DECK)==-1);
        ((unsigned char *)s)[bases[LIST_RELATED][pic]-2]=v;
        b=a;
        assert(eur_move(&a,LIST_TRUNK,LIST_DECK)==1);
        assert(pc_move(&b,LIST_TRUNK,LIST_DECK)==1);
        assert(view->first==(v!=1) && !memcmp(&a,&b,sizeof a));
    }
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
    static CardStore before,expected;
    before=*s;
    assert(eur_move(page,dest,LIST_TRUNK)==1);
    assert(s->amounts[dest]==2 && !s->amounts[LIST_TRUNK]);
    expected=*s;*s=before;
    assert(pc_move(&clone,dest,LIST_TRUNK)==1);
    assert(!memcmp(page,&clone,sizeof clone) && !memcmp(s,&expected,sizeof expected));
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    gSave.language=1;pc_bind_card_tables(&cards);CardData_Load(1);assert(pc_deck_load_tables());
    stale();
    int n=0;
    for(int id=4007;id<7000 && n<32;id++)if(Card_GetFrame(id)==FRAME_SPELL){
        for(int d=LIST_DECK;d<=LIST_SIDE;d++)for(int f=0;f<=1;f++){
            check(id,f,PAGE_DECK_EDIT,d);check(id,f,PAGE_DECK_TUNE,d);
        }
        n++;
    }
    assert(n==32);printf("%d filtered moves and %d matching controls\n",n*4,n*4);
}
