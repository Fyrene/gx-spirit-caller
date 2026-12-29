#include "selector.h"
#include "tests.h"
#include "list_owner.h"
#include "links/reply.h"
extern int gOv002_AiState;
extern unsigned short gOv002_AiAttackReplyCardIds[61], gOv002_AiDamageStepReplyCards[23];
extern const PcAiEntry gOv002_AiCardRules[276];
extern int Card_IsMonster(int id);

int Ov002_AiTryMonsterReply(int player) {
    unsigned int i;
    for (i = 0; i < 0x114; i++) {
        if (Card_IsMonster(gOv002_AiCardRules[i].card)) {
            if (Ov002_AiTryReplyCard(player, &gOv002_AiCardRules[i], 0))
                return 1;
        }
    }
    return 0;
}
int Ov002_AiChooseEventReply(int player, PcTrigger *arg1) {
    PcAiEntry rec;
    unsigned int i;
    const PcAiEntry *p;
    gOv002_AiState = player;
    if (gOv002_Chain.reactions.count != 0) {
        switch (gOv002_Chain.reactions.kind[0]) {
        case 0x12:
        case 0x13:
            rec.function = test_Ov002_AiTestAttackDeclarationReply;
            for (i = 0; i < 0x3d; i++) {
                rec.card = gOv002_AiAttackReplyCardIds[i];
                if (Ov002_AiTryReplyCard(player, &rec, arg1))
                    return 1;
            }
            break;
        case 0x14:
            rec.function = test_Ov002_AiTestDamageStepReply;
            for (i = 0; i < 0x17; i++) {
                rec.card = gOv002_AiDamageStepReplyCards[i];
                if (Ov002_AiTryReplyCard(player, &rec, arg1))
                    return 1;
            }
            break;
        }
    }
    p = gOv002_AiEventReplyCards;
    for (i = 0; i < 0xca; i++, p++) {
        if (Ov002_AiTryReplyCard(player, p, arg1))
            return 1;
    }
    if (arg1 == 0) {
        if (Ov002_AiTryMonsterReply(player))
            return 1;
    }
    return 0;
}

int Ov002_AiChooseChainReply(int player, PcTrigger *arg1) {
    unsigned int i;
    const PcAiEntry *p;

    gOv002_AiState = player;

    p = gOv002_AiChainReplyRules;
    for (i = 0; i < 0x5d; i++, p++) {
        if (Ov002_AiTryReplyCard(player, p, arg1) != 0)
            return 1;
    }

    if (player == (int)(arg1->side ^ arg1->flag14) && Card_IsMonster(arg1->id) == 0 &&
        arg1->id != 0x13f9) {
        return 0;
    }
    return Ov002_AiChooseEventReply(player, arg1);
}
