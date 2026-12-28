#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "game/ov002_duel.h"
Ov002Duel data_ov002_022cf16c;
#define bytes ((char *)&data_ov002_022cf16c)
/* TABLES */
static int hand(int side,int key,int *frame){
    frame[0]=0x0228dc4c;
    return Ov002_FindInHandById(side,key);
}
/* SOURCE */
int main(void){
    int pairs=0,terminal=0;
    for(int id=0;id<8192;id++){
        assert(!Card_HasSameName(id,0x0228dc1c));
        assert(!Card_HasSameName(id,0x0228dc4c));
        int next[2]={0};
        int n=func_0202f620(id,next);
        if(Card_IsLvMonster(id) && !n){
            assert(id==0x1823 || id==0x1906);
            terminal++;
        }
        for(int p=0;p<2;p++)for(int j=0;j<5;j++)for(int x=0;x<8;x++){
            Ov002Player *r=&data_ov002_022cf16c.players[p];
            r->slots[j].card.id=id;
            r->handCount=(x&1)?80:0;
            r->deckCount=(x&2)?80:0;
            r->hand[79].id=(x&4)&&n?next[n-1]:1;
            r->deck[79].id=n?next[n-1]:1;
            int a=eur(p,j),b=func_ov002_0228dbe4(p,j);
            assert(a==b);
            if(!n)assert(!a);
            pairs++;
        }
    }
    assert(terminal==2);
    printf("LV search %d pairs and 16384 return-address comparisons\n",pairs);
}
