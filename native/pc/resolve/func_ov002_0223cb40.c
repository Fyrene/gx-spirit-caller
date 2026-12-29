#include "game/ov002_duel.h"

typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; } Card;
typedef struct { u16 id; u16 side:1; u16 pad:13; u16 flip:1; u16 top:1; } Self;
struct State { char pad0[0x494]; u32 start; u16 entries[128]; char pad1[0x10]; int state; char pad2[0xf0]; int key; int value; u32 max; int unk; u32 count; int flag; int slots[5]; };
extern struct State gOv002_Chain;

extern int Card_AllowsFusionSubstitute(int x);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern void Ov002_SelectListCardByOrder(int id);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_GetFusionMaterialCount(int key);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int a,int b);
extern int Ov002_MatchFusionMaterialSlot(int a,int b,int c);
extern int Ov002_ResolveFusionSummon(Self *);
extern int Ov002_CountListableCards(int, int, int);
extern int Ov002_CanActivateEffect(void *p, void *q);
#include "dialog_text.h"
extern void pc_request_text(int, const char *);
extern void pc_request_number(char out[256], const char *, int);
int Ov002_ResolveFusionFromList(Self *self, void *other)
{
    char buf[256];
    u32 side = self->side ^ self->flip;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, other) == 0) return 0;
        Ov002_ShowPrompt(side,0x5b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(side,6,self->id,0);
        return 0x7e;
    case 0x7e:
    {
        Card *p;
        gOv002_Chain.key = ((Card *)Ov002_GetChosenListCard())->id;
        p = (Card *)Ov002_GetChosenListCard();
        gOv002_Chain.value = ((Card *)Ov002_GetChosenListCard())->value * 2 + p->bit;
        gOv002_Chain.max = Ov002_GetFusionMaterialCount(gOv002_Chain.key);
        gOv002_Chain.flag = Card_AllowsFusionSubstitute(gOv002_Chain.key) == 0;
        gOv002_Chain.count = 0;
        Ov002_LoadFusionRequirements();
        if (gOv002_Chain.key == 0x1a4e) Ov002_ShowPrompt(side,0x5c);
        else {
            pc_request_number(buf, DialogText_Get(12), gOv002_Chain.max);
            pc_request_text(side, buf);
        }
        return 0x7d;
    }
    case 0x7d:
        if (gOv002_Chain.key == 0x1a4e) {
            if (gOv002_Chain.count >= 2) {
                Ov002_OpenCardList(side,0x48,self->id,gOv002_Chain.key);
                return 0x7c;
            }
        } else if (Ov002_CountFreeMonsterZones(side) != 0 || gOv002_Chain.count != 0) {
            if (gOv002_Chain.key == 0x157e) {
                u32 n = 5 - gOv002_Chain.count;
                if (n >= 32) n = 32;
                Ov002_OpenCardList(side,n+6,self->id,gOv002_Chain.key);
                return 0x7c;
            } else {
                u32 n = gOv002_Chain.max - gOv002_Chain.count;
                if (n == (u32)Ov002_CountListableCards(side,self->id,gOv002_Chain.key)) {
                    if (n >= 32) n = 32;
                    Ov002_OpenCardList(side,n+6,self->id,gOv002_Chain.key);
                    return 0x7c;
                }
            }
        }
        Ov002_OpenCardList(side,6,self->id,gOv002_Chain.key);
        return 0x7c;
    case 0x7c:
    {
        u32 i, n;
        Card *p;
        u32 id;
        for (i=0; i < (n=gOv002_Duel.dialogResult); i++) {
            Ov002_SelectListCardByOrder(i+1);
            id = ((Card *)Ov002_GetChosenListCard())->id;
            if (Ov002_GetChosenListArea() == 14) Ov002_MatchFusionMaterialCard(id,1);
            else Ov002_MatchFusionMaterialSlot(side,Ov002_GetChosenListArea(),1);
            p = (Card *)Ov002_GetChosenListCard();
            gOv002_Chain.entries[(gOv002_Chain.start + gOv002_Chain.count)&127] = ((Card *)Ov002_GetChosenListCard())->value * 2 + p->bit;
            gOv002_Chain.count++;
        }
        if (gOv002_Chain.count < gOv002_Chain.max) return 0x7d;
        if (gOv002_Chain.key == 0x1a4e) {
            if (gOv002_Chain.count == 2 && gOv002_Chain.count - n < 2) {
                gOv002_Chain.slots[1] = 7;
                if (Ov002_CountListableCards(side, self->id, gOv002_Chain.key) != 0) return 0x7d;
            }
            gOv002_Chain.max = gOv002_Chain.count;
        }
        gOv002_Chain.count = 0;
        return 0x64;
    }
    default: return Ov002_ResolveFusionSummon(self);
    }
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveFusionFromList, 0)
