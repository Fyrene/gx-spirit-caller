#include <stdlib.h>
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "pc/hand_write.c"
#include "pc/deck_write.c"
Ov002Duel gOv002_Duel;
static int kind,expected;
int Card_IsToken(int id){assert(id==expected);return kind==1?7:0;}
int Card_GetFrame(int id){assert(id==expected);return kind==2?3:1;}
void Ov002_CopyCardWord(Ov002CardWord *d,const Ov002CardWord *s){memcpy(d,s,4);}
int Ov002_TakeDeckCardAt(int p,unsigned i,int *out){(void)p;(void)i;(void)out;abort();}
struct Rec3754 {unsigned id:13,flag13:1;};
static Ov002Duel ref;
#undef gOv002_Duel
#define gOv002_Duel ((char *)&ref)
#define gOv002_HandCounts ((char *)&ref+12)
static int extra(int p,const void *word){
    char *row=(char *)&ref+0x868*p;
    int *n=(int *)(row+24);
    memcpy(row+928+4*(*n),word,4);
    return ++*n;
}
/* EUR */
#undef gOv002_Duel
int main(void){
    int n=0;
    for(int p=0;p<2;p++)
    for(kind=0;kind<3;kind++)
    for(unsigned w=0;w<65536;w++){
        expected=w&8191;
        unsigned word=w|(w*40503u<<16);
        memset(&ref,0x55,sizeof ref);
        for(int i=0;i<2;i++){
            ref.players[i].handCount=w%80;
            ref.players[i].extraCount=w%30;
        }
        memcpy(&gOv002_Duel,&ref,sizeof ref);
        int r=eur_add(p,(struct Rec3754 *)&word);
        assert(Ov002_AddToHand(p,&word)==r);
        assert(!memcmp(&ref,&gOv002_Duel,sizeof ref));
        n++;
    }
    printf("%d hand append pairs\n",n);
}
