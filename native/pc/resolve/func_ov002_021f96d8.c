#include "game/ov002_duel.h"

struct St { u16 f0; u16 bit:1; u16 rest:15; u16 f4[4]; u16 fc; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
#include "request/request.h"
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Card_GetAttack(u32 id);
extern int Ov002_FilterHandMonsterByTargetAttack(int player, int kind, int idx);
int Ov002_StartSendHandMonsterAndStoreAttack(struct St *p) {
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_ShowPrompt(p->bit, 0x3a);
        if (gOv002_PlayerTypes[p->bit] == 1)
            Ov002_AiPickTarget(p->bit, 2, Ov002_FilterHandMonsterByTargetAttack);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterHandMonsterByTargetAttack));
        gOv002_Chain.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int player = gOv002_Duel.selectedPlayer;
            int idx = gOv002_Duel.selectedIndex;
            Ov002_SendHandCardAsCost(player, idx);
            p->fc = Card_GetAttack(gOv002_Duel.players[(u32)player & 1].hand[idx].id);
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSendHandMonsterAndStoreAttack)
