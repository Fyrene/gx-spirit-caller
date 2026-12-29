#include "game/ov002_duel.h"

struct St { u16 f0; u16 bit:1; u16 field:5; u16 rest:10; u16 pad[2]; u16 id; u16 mask; u16 count; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a,int b);
extern void Ov002_OpenCardList(int a,int b,int c,int d);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_TributeOwnSlot(int a,int b);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_SlotMatchesFusionRequirement(int a,int b,int c);
extern int Ov002_GetFusionMaterialCount(int key);
extern int Ov002_GetFusionMaterialRequirement(int key,int idx);
extern int Ov002_EffectFitsSlot(void *a0,int a1,int a2);
extern void Ov002_StartKind10SlotSelection(int a,int b,int (*c)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_StartChooseFusionAndTributeMaterials(struct St *p) {
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_ShowPrompt(p->bit,0x1a);
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_OpenCardList(p->bit,6,p->f0,0);
        Ov002_BeginEventGroup();
        gOv002_Chain.step++;
        return 0;
    case 2:
        p->id = (unsigned)(*Ov002_GetChosenListCard() << 19) >> 19;
        p->mask=0;
        p->count=0;
        Ov002_ShowPrompt(p->bit,0x12);
        gOv002_Chain.step++;
        return 0;
    case 3:
        Ov002_StartKind10SlotSelection(p->bit,1,Ov002_EffectFitsSlot);
        gOv002_Chain.step++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked()!=0) {
            int idx, base, i, player, id, n;
            id=p->id;
            player=gOv002_Duel.selectedPlayer;
            base=gOv002_Duel.selectedArea;
            idx=gOv002_Duel.selectedIndex;
            n=Ov002_GetFusionMaterialCount(id);

            for (i=0;i<n;i++) {
                if (!(p->mask & (1<<i))) {
                    if (Ov002_SlotMatchesFusionRequirement(Ov002_GetFusionMaterialRequirement(id,i),player,base+idx)!=0) {
                        p->mask |= 1<<i;
                        break;
                    }
                }
            }
            Ov002_TributeOwnSlot(player,base+idx);
            p->count++;
            if (p->count >= n-1) {
                gOv002_Chain.step++;
                return 0;
            }
        }
        gOv002_Chain.step--;
        return 0;
    case 5:
        Ov002_TributeOwnSlot(p->bit,p->field);
        Ov002_EndEventGroup();
        gOv002_Chain.step++;
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartChooseFusionAndTributeMaterials)
