#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/board_message.c"
/* EUR */
_Alignas(8) char data_ov002_022d1910[256];
static void *closed[4];
static int count;
static void capture(void *h){assert(count<4);closed[count++]=h;}
int Script_Close(void *h){capture(h);return 1;}
int Ov002_GetDuelEffectPosition(char *p,int a,int b,int c,void *v){
    (void)p;int xyz[]={a,b,c};memcpy(v,xyz,sizeof xyz);return 1;
}
int main(void){
    int runs=0,tokens[2];
    void *handles[]={NULL,(void *)(intptr_t)-1,&tokens[0],&tokens[1]};
    for(int mode=1;mode<=27;mode++)for(unsigned i=0;i<4096;i++){
        BoardMessage m;
        memset(&m,0,sizeof m);
        m.source=(BoardCard){i&1,i>>1,i>>4,i>>2};
        m.waiting=m.timer=m.step=m.overlap=42;
        for(int j=0;j<2;j++){
            m.effects[j]=handles[(i>>(6+j*2))&3];
            m.active[j]=(BoardCard){j,m.source.slot+(i>>10&1),17,3};
        }
        unsigned word=i*2654435761u;
        memcpy(data_ov002_022d1910+0x90,&word,4);
        _Alignas(8) char buf[0xd60]={0};
        memcpy(buf+0xc54,&m.mode,0xd60-0xc54);
        count=0;
        for(int k=0;k<2;k++){
            assert(reference(buf,mode,word)==1);
            int before=count;
            assert(pc_board_request(&m,mode,word,capture)==1);
            assert(!memcmp(buf+0xc54,&m.mode,0xd60-0xc54));
            assert(count==before*2 && before<=1);
            if(before)assert(closed[0]==closed[1]);
            count=0;runs++;
        }
    }
    printf("%d repeated message requests\n",runs);
}
