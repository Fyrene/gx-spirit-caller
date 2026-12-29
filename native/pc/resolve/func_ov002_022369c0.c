#include "game/ov002_duel.h"

struct Arg { unsigned short id; unsigned short side:1; unsigned short pad:13; unsigned short other:1; unsigned short top:1; };
struct Global { char pad[0x5a8]; int state; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Arg *p, int unused1);
extern int Ov002_GetCardListArgument(struct Arg *p);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveSummonOrAddDeckChoice(struct Arg *p, int unused) {
    int side = p->side ^ p->other;
    struct Record *r;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_ListCards(side, p->id, Ov002_GetCardListArgument(p)) == 0) {
            Ov002_ShowPrompt(side, 0x15);
            return 0x78;
        } else {
            Ov002_ShowPrompt(side, 0x5e);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(side, 6, p->id, Ov002_GetCardListArgument(p));
        return 0x7d;
    case 0x7d:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused) != 0 && Ov002_CanSpecialSummonCard(side, ((struct Record *)Ov002_GetChosenListCard())->card) != 0) {
            if (gOv002_PlayerTypes[side] == 1) {
                gOv002_Duel.dialogResult = ((struct Record *)Ov002_GetChosenListCard())->card == 0x18aa;
            } else {
                r = (struct Record *)Ov002_GetChosenListCard();
                Ov002_AskYesNoAboutCard(0x35, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit);
            }
            return 0x7c;
        } else {
            gOv002_Duel.dialogResult = 0;
            return 0x7c;
        }
    case 0x7c:
        if (gOv002_Duel.dialogResult != 0) {
            Ov002_StartSpecialSummonAskPosition(side, Ov002_GetChosenListCard(), 1, (unsigned int)p->id << 16);
        } else {
            Ov002_AddDeckCardToHand(side, Ov002_GetChosenListCard());
        }
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSummonOrAddDeckChoice)
