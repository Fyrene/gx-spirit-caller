#include "screen.h"
typedef unsigned short u16;
typedef struct { u16 f0,f2,f4,f6; char pad[0x804]; int active,state; } State;
extern State gOv002_CommandQueue;
extern char data_ov002_022d016c[];
extern char gOv002_Duel[];
extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_RetargetSlotLinks(u16, u16);
extern int Ov002_IsScreenCommandBusy(int arg);
static inline u16 pack(int side,int slot) { return (unsigned char)side | ((unsigned char)slot << 8); }
void Ov002_CommandShuffleMonsterSlots(void) {
    int side = (gOv002_CommandQueue.f0 & 0x8000) ? 1 : 0;
    int value = gOv002_CommandQueue.f2 | (gOv002_CommandQueue.f4 << 16);
    int count, i;
    int mask = gOv002_CommandQueue.f6;
    int original[5];
    int shuffled[5];
    char saved[100];
    switch(gOv002_CommandQueue.state) {
    case 0:
        count=0;
        for(i=0;i<5;i++) {
            if((mask >> i)&1) { shuffled[count]=i; original[count]=i; count++; }
        }
        if(count<=1) { gOv002_CommandQueue.active=0; return; }
        *(int *)(data_ov002_022d016c+0xce4)=value;
        for(i=count-1;i>0;i--) {
            int j=Ov002_Random(i+1);
            int t=shuffled[i]; shuffled[i]=shuffled[j]; shuffled[j]=t;
        }
        for(i=0;i<count;i++) Ov002_RetargetSlotLinks(pack(side,original[i]),pack(side+2,original[i]));
        for(i=0;i<count;i++) Ov002_CopyDuelBytes((saved+original[i]*20),(gOv002_Duel+(side&1)*0x868+0x30+original[i]*20),20);
        for(i=0;i<count;i++) Ov002_CopyDuelBytes((gOv002_Duel+(side&1)*0x868+0x30+shuffled[i]*20),(saved+original[i]*20),20);
        for(i=0;i<count;i++) Ov002_RetargetSlotLinks(pack(side+2,original[i]),pack(side,shuffled[i]));
        for(i=0;i<count;i++) *(unsigned int *)(gOv002_Duel+(side&1)*0x868+shuffled[i]*20+0x40)&=~0x100;
        Ov002_StartScreenCommand(0x27,side,mask,0);
        gOv002_CommandQueue.state++;
        break;
    case 1:
        if(Ov002_IsScreenCommandBusy(0x27)==0) gOv002_CommandQueue.active=0;
        break;
    }
}
