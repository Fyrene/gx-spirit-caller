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
extern int gOv002_DuelInfo[];
extern char gOv002_DuelScene[],gOv002_Dialog[];
extern struct { char pad[0x20]; int flag; } gOv002_CardInfo;
extern struct { char pad[0xec]; u16 value; } data_ov002_022d1910;
extern AEObj gOv002_ActionMenu;

extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void),Touch_IsReleased(void),Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int,int,int,int);
extern int Ov002_IsWaitingForPlayer(int);
extern void Ov002_SetCardTextView(int);
extern void Ov002_UpdateBoardCard(Node *);
extern void Ov002_UpdateHandView(Obj *);
extern void Ov002_UpdatePileView(char *);
extern int Ov002_DoesDialogCaptureInput(ObjA16 *);
extern void *Ov002_FetchBoardCardEntry(char *,int,int,int);
extern int Ov002_SelectBoardByTouch(char *,int,int);
extern void Ov002_HandleBoardKeys(char *);
extern int Ov002_CanPickCursorCard(char *);
/* This caller passes self to both helpers, which ignore it. */
extern void Ov002_LoadOpponentWaitIcon(char *);
extern int Ov002_CanTouchBoard(char *);
extern void Ov002_SetActionMenuActive(AEObj *,u16);
extern int Ov002_OpenActionMenu(void *,int);
extern void Ov002_ConfirmFieldSelection(AEObj *);
extern void Ov002_PressActionButton(void *,int);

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
void Ov002_UpdateBoard(void *storage) {
    BoardNavigation *board=storage;
    char *self=storage;
    int i,j;
    int x,y,x2,y2;
    Bits old,flags;
    int changed,hit;
    Node *node;
    board->missed=0;
    if (Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]^1)) {
        board->opponentFrames++;
        if (board->opponentFrames==30) {
            Ov002_SetActionMenuActive(&gOv002_ActionMenu,1);
            Ov002_LoadOpponentWaitIcon(self);
        }
    } else {
        if (board->opponentFrames!=0 && !Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]) && gOv002_ActionMenu.f0!=0) {
            if (I(gOv002_DuelScene,0xc8)) Ov002_SetCardTextView(0);
            Ov002_SetActionMenuActive(&gOv002_ActionMenu,0);
        }
        board->opponentFrames=0;
    }
    if (I(gOv002_DuelScene,0xd4)<=0) {
        if ((Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]) || board->opponentFrames>=15) && !Ov002_DoesDialogCaptureInput((ObjA16 *)gOv002_Dialog)) {
            if (Touch_IsHeld()) {
                if (Ov002_CanTouchBoard(self) || I(gOv002_Dialog,0)) {
                    changed=I(gOv002_DuelScene,0xd0)!=0;
                    I(gOv002_DuelScene,0xd0)=0;
                    Touch_GetPoint(&x,&y);
                    old=board->cursor.bits;
                    hit=Ov002_SelectBoardByTouch(self,x,y);
                    if (changed || old.a!=board->cursor.bits.a || old.b!=board->cursor.bits.b || old.c!=board->cursor.bits.c) {
                        gOv002_CardInfo.flag=1;
                        data_ov002_022d1910.value=0xffff;
                        if (Touch_IsPressed()) Sound_PlayEffect(0x38,-1,0,3);
                    }
                    if (!hit) board->missed=1;
                    if (Touch_IsPressed() && hit) {
                        if (board->lastPressed==board->cursor.raw) {
                            board->confirmed=1;
                            if (Touch_IsPressedTwice()) {
                                switch (gOv002_ActionMenu.slots[0]) {
                                case 0:
                                case 1:
                                    Ov002_PressActionButton(&gOv002_ActionMenu,0);
                                    break;
                                }
                            }
                        }
                        board->lastPressed=board->cursor.raw;
                    }
                }
            } else if (Touch_IsReleased()) {
                if (Ov002_CanTouchBoard(self)) {
                    Touch_GetPoint(&x2,&y2);
                    if (Ov002_SelectBoardByTouch(self,x2,y2) && gOv002_ActionMenu.f0 && board->lastPressed==board->cursor.raw) {
                        if (Ov002_CanPickCursorCard(self)) Ov002_ConfirmFieldSelection(&gOv002_ActionMenu);
                        else if (board->confirmed) Ov002_OpenActionMenu(&gOv002_ActionMenu,0);
                    }
                }
                board->lastPressed=board->cursor.raw;
                board->confirmed=0;
            } else if (!I(gOv002_DuelScene,0xd0)) Ov002_HandleBoardKeys(self);
        }
    }
    for (i=0;i<2;i++) Ov002_UpdateHandView(&board->hands[i].obj);
    for (i=0;i<2;i++) {
        for (j=0;j<5;j++) Ov002_UpdateBoardCard(&board->extra[i][j]);
        for (j=0;j<=10;j++) Ov002_UpdateBoardCard(&board->slots[i][j]);
    }
    for (i=0;i<2;i++) {
        for (j=0;j<4;j++) Ov002_UpdatePileView(board->effects[i][j].bytes);
    }
    if (board->closeCountdown) {
        board->closeCountdown--;
        if (board->closeCountdown==0 && I(gOv002_DuelScene,0xc8)) Ov002_SetCardTextView(0);
    }
    board->frames++;
    if (board->cooldown) board->cooldown--;
    if (board->slide>0) board->slide--;
    if (board->slide<0) board->slide++;
    if (board->mode==3 && board->progress<0x80) board->progress+=0x10;
    if (board->mode==4 && board->progress<0x100) board->progress+=0x10;
    if (I(gOv002_DuelScene,0xd0)==2 && I(gOv002_Dialog,0x10)) {
        Ov002_ShowCardTextForId(&gOv002_CardTextView,I(gOv002_Dialog,0x10));
        return;
    }
    node=Ov002_FetchBoardCardEntry(self,board->cursor.bits.a,board->cursor.bits.b,board->cursor.bits.c);
    if (node && node->active) {
        flags=node->flags;
        if (flags.d || ((gOv002_DuelInfo[1]==flags.a && flags.b!=13) || gOv002_Duel.duelKind==3)) {
            Ov002_ShowCardTextForId(&gOv002_CardTextView,node->key);
            return;
        }
        Ov002_ShowCardTextForId(&gOv002_CardTextView,0);
        return;
    }
    Ov002_ShowCardTextForId(&gOv002_CardTextView,-1);
}
