#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "menu/menu.h"
typedef unsigned u32;
typedef unsigned short u16;
static struct {int state;} gOv002_DuelScene;
static struct {int x,width;} gTextState;
static int finished;
#define Text_IsFinished(p) finished
_Alignas(8) static unsigned char host_io[0x2000];
static int calls[128],n,handles[2],released;
#define Memory_FreeBlock(p) do{assert((p)==&handles[released]);released++;}while(0)
#define Ov002_OpenDialog(a,b,c,d) assert(0)
static void Ov002_MarkDuelBonusSeen(int arg){assert(n<128);calls[n++]=arg;}
/* SOURCE */
static void add(PcMenu *p,int kind,int native){
    if(native){int rows=1;
        /* PC */
    }else{int result=1;
        /* EUR */
    }
}
int main(void){
    int matched=0,wrapped=0;
    for(int k=1;k<=117;k++)for(int width=0;width<=255;width++)for(finished=0;finished<=1;finished++){
        gTextState.x=gTextState.width=width;
        PcMenu a={.active=1,.mode=11,.closing=1,.invalid=1,.ids=handles,.entries=handles+1},b=a;
        add(&a,k,0);add(&b,k,1);
        assert(!memcmp(&a,&b,sizeof a));
        unsigned char image[0x50];
        memset(host_io+0x1000,width,sizeof image);
        gOv002_DuelScene.state=2;
        released=n=0;ref(&a);
        assert(released==2 && !gOv002_DuelScene.state && n==a.count && calls[0]==k-4);
        memcpy(image,host_io+0x1000,sizeof image);
        if(n==2){assert(calls[1]==(0x8000|k)-4);wrapped++;}
        else matched++;
        memset(host_io+0x1000,width,sizeof image);
        gOv002_DuelScene.state=2;
        released=n=0;Ov002_UpdateDialog(&b);
        assert(released==2 && !gOv002_DuelScene.state && n==b.count && calls[0]==k-4);
        if(n==2)assert(calls[1]==(0x8000|k)-4);
        assert(!memcmp(&a,&b,sizeof a) && !memcmp(image,host_io+0x1000,sizeof image));
    }
    printf("reward close %d single and %d matching continuations\n",matched,wrapped);
}
