#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
extern int G2d_ReserveSpriteSlots(SpriteManager *,u16,u16,int);
extern int NNS_G2dGetNewOamManagerInstance(void *,u16,u16,u16,u16,int);
extern void NNS_G2dInitOamManagerModule(void);
extern void reset_reference(void);
typedef struct { u16 from,to,current; } Area;
typedef struct { int index; Area slots,extra; u16 id; int active; } State;
extern int eur0(State *,u16,u16,int);
extern int eur1(State *,u16,u16,u16,u16,int);
_Static_assert(offsetof(SpriteManager,id)==16 && offsetof(SpriteManager,copyWhole)==20 &&
               offsetof(SpriteManager,unk18)==sizeof(State),"EUR manager prefix");
static int calls,denied,outcome,fields;
static void check(int whole,int first,int count,int af,int ac,int screen)
{
    SpriteManager actual;
    State ref;
    memset(&actual,0xa5,sizeof actual);
    memset(&ref,0xa5,sizeof ref);
    int expected=whole?eur0(&ref,first,count,screen):eur1(&ref,first,count,af,ac,screen);
    int ok=whole?G2d_ReserveSpriteSlots(&actual,first,count,screen):
        NNS_G2dGetNewOamManagerInstance(&actual,first,count,af,ac,screen);
    calls++;
    denied+=!expected;
    outcome+=ok!=expected;
    fields+=memcmp(&actual,&ref,18)!=0 || actual.copyWhole!=ref.active || (unsigned)actual.unk18!=0xa5a5a5a5u;
}
int main(void)
{
    for(int full=0;full<=1;full++)for(int n=4;n<=128;n+=4)
    for(int offset=0;offset<=128-n;offset+=4)for(int repeat=0;repeat<32;repeat++){
        NNS_G2dInitOamManagerModule();
        reset_reference();
        for(int s=0;s<2;s++){
            check(full,offset,n,offset/4,n/4,s);
            check(0,offset+n-1,1,0,0,s);
            check(0,offset,1,0,0,s);
            check(0,offset+n-1,1,offset/4,1,s);
            check(0,offset+n-1,1,(offset+n)/4-1,1,s);
            check(full,offset,n,offset/4,n/4,s);
        }
    }
    for(int s=0;s<2;s++){
        NNS_G2dInitOamManagerModule();
        reset_reference();
        check(0,0,8,2,4,s);
        check(0,32,8,2,4,s); /* free slots, busy matrices */
        check(0,32,8,0,0,s); /* partial reservation stays */
    }
    printf("%d requests, %d EUR conflicts, %d result and %d record differences\n",
           calls,denied,outcome,fields);
    return !denied || outcome || fields;
}
