#include "game/ov002_duel.h"

#include <string.h>
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern Ov002CardWord *Ov002_GetListCardByOrder(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
int Ov002_RunCardListChoiceRequest(int self, int id) {
    int amount = gOv002_Duel.requestValues[1];
    int value;
    int i;
    Ov002CardWord *p;
    Ov002CardWord chosen;
    switch (gOv002_Duel.requestState) {
    case 0:
        switch (id) {
        case 0x132f:
        case 0x13ed:
        case 0x1717:
        case 0x17f4:
            Ov002_ShowPrompt(self, 0xf6);
            break;
        case 0x14ee:
        case 0x1522:
        case 0x1531:
        case 0x166b:
        case 0x1746:
            if (Ov002_CountListableCards(self, id, amount) == 0) {
                Ov002_ShowPrompt(self, 0xd);
                gOv002_Duel.replyValues[0] = 0;
                gOv002_Duel.replyValues[1] = 0;
                return 1;
            }
            Ov002_ShowPrompt(self, 0x121);
            break;
        case 0x1616:
            Ov002_ShowPrompt(self, 0x5e);
            break;
        case 0x1712:
        case 0x1818:
        case 0x198e:
            Ov002_ShowPrompt(self, 0x11d);
            break;
        case 0x1796:
            Ov002_ShowPrompt(self, 0x16);
            break;
        case 0x14c2:
        case 0x19c0:
            Ov002_ShowPrompt(self, 0x56);
            break;
        }
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        switch (id) {
        case 0x132f:
        case 0x14c2:
        case 0x1717:
        case 0x1796:
        case 0x1818:
        case 0x19c0:
            Ov002_OpenCardList(self, 6, id, 1);
            break;
        case 0x13ed:
            Ov002_OpenCardList(self, 0x4a, id, 0);
            break;
        case 0x14ee:
        case 0x1712:
            if (amount >= 0x20)
                amount = 0x20;
            Ov002_OpenCardList(self, amount + 6, id, 0);
            break;
        case 0x15dd:
            if (amount >= 0x20)
                amount = 0x20;
            Ov002_OpenCardList(self, amount + 0x27, id, 0);
            break;
        case 0x1522:
        case 0x1531:
        case 0x1616:
        case 0x166b:
        case 0x1746:
        case 0x17f4:
            Ov002_OpenCardList(self, 6, id, amount);
            break;
        case 0x198e:
            value = Ov002_CountListableCards(self, id, amount);
            if (value >= Ov002_CountFreeMonsterZones(self))
                value = Ov002_CountFreeMonsterZones(self);
            if (value >= 0x20)
                value = 0x20;
            Ov002_OpenCardList(self, value + 6, id, amount);
            break;
        }
        gOv002_Duel.requestState++;
        return 0;
    case 2:
        switch (id) {
        case 0x14ee:
        case 0x15dd:
        case 0x1712:
        case 0x198e:
            value = gOv002_Duel.dialogResult;
            if ((u32)value > 7)
                value = 7;
            gOv002_Duel.replyValues[0] = value;
            for (i = 0; i < gOv002_Duel.replyValues[0]; i++) {
                p = Ov002_GetListCardByOrder(i + 1);
                gOv002_Duel.replyValues[i + 1] = (p->index << 1) + p->player;
            }
            return 1;
        default:
            memcpy(&chosen, Ov002_GetChosenListCard(), sizeof chosen);
            gOv002_Duel.replyValues[0] = chosen.id;
            gOv002_Duel.replyValues[1] = (chosen.index << 1) + chosen.player;
            return 1;
        }
    }
    return 0;
}
