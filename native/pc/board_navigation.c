/* EUR 022a86ec, field navigation. The original node readers still
 * consume contiguous arrays. Validate their strides and the panel tail. */
#include "card_focus.h"
#include "duel.h"
#include <stddef.h>
typedef unsigned short u16;
typedef struct { char bytes[0x2c]; } Effect;
typedef struct { u16 a:1,b:5,c:8,d:1,e:1; } Bits;
typedef struct { signed char active,speed,angle,view; short status,x,y; Bits flags; int key,fade; } Node;
typedef struct { char pad[0xa]; Bits bits; char pad1[8]; } Entry;
typedef struct { Entry entries[8]; char pad[4]; int count,base,cur,prev,timer,pad2; unsigned int mask[1]; } Obj;
typedef struct { Obj obj; char pad[0xc]; } Panel;
typedef struct { char pad[4]; int f4; char pad8[0x2c]; int f34; } ObjA16;
typedef struct { u16 f0; u16 flag0:1,field:5,padbits:10; int pad[6]; int slots[3]; int pad2[5]; int a,pad3,b; } AEObj;
extern int data_ov002_022cd73c[];
extern char data_ov002_022d0f2c[],data_ov002_022d11bc[];
extern struct { char pad[0x20]; int flag; } data_ov002_022d1a48;
extern struct { char pad[0xec]; u16 value; } data_ov002_022d1910;
extern AEObj data_ov002_022d1a9c;

extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void),Touch_IsReleased(void),Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int,int,int,int);
extern int func_ov002_021ca6f8(int);
extern void func_ov002_0229a414(int);
extern void func_ov002_0229d32c(Node *);
extern void func_ov002_0229e194(Obj *);
extern void func_ov002_0229e844(char *);
extern int func_ov002_022a16fc(ObjA16 *);
extern void *func_ov002_022a6324(char *,int,int,int);
extern int func_ov002_022a7054(char *,int,int);
extern void func_ov002_022a74e0(char *);
extern int func_ov002_022a8454(char *);
/* This caller passes self to both helpers, which ignore it. */
extern void func_ov002_022a8530(char *);
extern int func_ov002_022a8694(char *);
extern void func_ov002_022ae9c0(AEObj *,u16);
extern int func_ov002_022aea30(void *,int);
extern void func_ov002_022aead0(AEObj *);
extern void func_ov002_022aec44(void *,int);

#define I(p,o) (*(int *)((char *)(p)+(o)))
typedef union { Bits bits; u16 raw; } BoardCursor;
typedef struct {
    Node slots[2][11], extra[2][5];
    Effect effects[2][4];
    Panel hands[2];
    int closeCountdown, missed, frames, opponentFrames, reserved[2];
    BoardCursor cursor;
    u16 pad;
    u16 lastPressed, pad2;
    int confirmed;
    int reserved2[9], cooldown, reserved3[9], slide;
    int reserved4[13], mode, progress;
} BoardNavigation;
_Static_assert(sizeof(Node)==20 && sizeof(Panel)==204,"field and hand strides");
_Static_assert(offsetof(BoardNavigation,hands)==0x3e0,"hand offset");
_Static_assert(offsetof(BoardNavigation,cursor)==0x590,"cursor offset");
_Static_assert(offsetof(BoardNavigation,slide)==0x5e8,"slide offset");
_Static_assert(offsetof(BoardNavigation,progress)==0x624,"progress offset");
void func_ov002_022a86ec(void *storage) {
    BoardNavigation *board=storage;
    char *self=storage;
    int i,j;
    int x,y,x2,y2;
    Bits old,flags;
    int changed,hit;
    Node *node;
    board->missed=0;
    if (func_ov002_021ca6f8(data_ov002_022cd73c[1]^1)) {
        board->opponentFrames++;
        if (board->opponentFrames==30) {
            func_ov002_022ae9c0(&data_ov002_022d1a9c,1);
            func_ov002_022a8530(self);
        }
    } else {
        if (board->opponentFrames!=0 && !func_ov002_021ca6f8(data_ov002_022cd73c[1]) && data_ov002_022d1a9c.f0!=0) {
            if (I(data_ov002_022d0f2c,0xc8)) func_ov002_0229a414(0);
            func_ov002_022ae9c0(&data_ov002_022d1a9c,0);
        }
        board->opponentFrames=0;
    }
    if (I(data_ov002_022d0f2c,0xd4)<=0) {
        if ((func_ov002_021ca6f8(data_ov002_022cd73c[1]) || board->opponentFrames>=15) && !func_ov002_022a16fc((ObjA16 *)data_ov002_022d11bc)) {
            if (Touch_IsHeld()) {
                if (func_ov002_022a8694(self) || I(data_ov002_022d11bc,0)) {
                    changed=I(data_ov002_022d0f2c,0xd0)!=0;
                    I(data_ov002_022d0f2c,0xd0)=0;
                    Touch_GetPoint(&x,&y);
                    old=board->cursor.bits;
                    hit=func_ov002_022a7054(self,x,y);
                    if (changed || old.a!=board->cursor.bits.a || old.b!=board->cursor.bits.b || old.c!=board->cursor.bits.c) {
                        data_ov002_022d1a48.flag=1;
                        data_ov002_022d1910.value=0xffff;
                        if (Touch_IsPressed()) Sound_PlayEffect(0x38,-1,0,3);
                    }
                    if (!hit) board->missed=1;
                    if (Touch_IsPressed() && hit) {
                        if (board->lastPressed==board->cursor.raw) {
                            board->confirmed=1;
                            if (Touch_IsPressedTwice()) {
                                switch (data_ov002_022d1a9c.slots[0]) {
                                case 0:
                                case 1:
                                    func_ov002_022aec44(&data_ov002_022d1a9c,0);
                                    break;
                                }
                            }
                        }
                        board->lastPressed=board->cursor.raw;
                    }
                }
            } else if (Touch_IsReleased()) {
                if (func_ov002_022a8694(self)) {
                    Touch_GetPoint(&x2,&y2);
                    if (func_ov002_022a7054(self,x2,y2) && data_ov002_022d1a9c.f0 && board->lastPressed==board->cursor.raw) {
                        if (func_ov002_022a8454(self)) func_ov002_022aead0(&data_ov002_022d1a9c);
                        else if (board->confirmed) func_ov002_022aea30(&data_ov002_022d1a9c,0);
                    }
                }
                board->lastPressed=board->cursor.raw;
                board->confirmed=0;
            } else if (!I(data_ov002_022d0f2c,0xd0)) func_ov002_022a74e0(self);
        }
    }
    for (i=0;i<2;i++) func_ov002_0229e194(&board->hands[i].obj);
    for (i=0;i<2;i++) {
        for (j=0;j<5;j++) func_ov002_0229d32c(&board->extra[i][j]);
        for (j=0;j<=10;j++) func_ov002_0229d32c(&board->slots[i][j]);
    }
    for (i=0;i<2;i++) {
        for (j=0;j<4;j++) func_ov002_0229e844(board->effects[i][j].bytes);
    }
    if (board->closeCountdown) {
        board->closeCountdown--;
        if (board->closeCountdown==0 && I(data_ov002_022d0f2c,0xc8)) func_ov002_0229a414(0);
    }
    board->frames++;
    if (board->cooldown) board->cooldown--;
    if (board->slide>0) board->slide--;
    if (board->slide<0) board->slide++;
    if (board->mode==3 && board->progress<0x80) board->progress+=0x10;
    if (board->mode==4 && board->progress<0x100) board->progress+=0x10;
    if (I(data_ov002_022d0f2c,0xd0)==2 && I(data_ov002_022d11bc,0x10)) {
        func_ov002_022b52e4(&data_ov002_022d1b64,I(data_ov002_022d11bc,0x10));
        return;
    }
    node=func_ov002_022a6324(self,board->cursor.bits.a,board->cursor.bits.b,board->cursor.bits.c);
    if (node && node->active) {
        flags=node->flags;
        if (flags.d || ((data_ov002_022cd73c[1]==flags.a && flags.b!=13) || data_ov002_022cf16c.duelKind==3)) {
            func_ov002_022b52e4(&data_ov002_022d1b64,node->key);
            return;
        }
        func_ov002_022b52e4(&data_ov002_022d1b64,0);
        return;
    }
    func_ov002_022b52e4(&data_ov002_022d1b64,-1);
}
