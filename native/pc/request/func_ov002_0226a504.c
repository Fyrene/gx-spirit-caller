#include "request.h"
#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern int gOv002_DuelInfo[];
extern int Ov002_AskYesNo(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_GetDuelRecord(int arg0);
extern void Ov002_SetDuelRecord(int id, int value);
extern void Ov002_UpdateDuelRecordMax(int self, int arg);
extern void Ov002_AddToDuelRecord(int self, int arg1);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueShowActiveCardEffects(int arg0, int arg1);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
int Ov002_RunCoinTossRequest(void) {
    int packed = gOv002_Duel.requestValues[1];
    int player = gOv002_Duel.requestPlayer;
    int count = packed & 255;
    int kind = (packed >> 8) & 255;
    int id = gOv002_Duel.requestValues[0];
    int i;
    switch (gOv002_Duel.requestState) {
    case 0:
        gOv002_Duel.replyValues[0] = 0;
        gOv002_Duel.replyValues[1] = 0;
        for (i = 0; i < count; i++) {
            int value = Ov002_Random(2);
            gOv002_Duel.replyValues[0] = value + (gOv002_Duel.replyValues[0] << 1);
            gOv002_Duel.replyValues[1] += value == kind ? 1 : 0;
        }
        Ov002_QueueCommand((player ? 0x8000 : 0) | 0x5c, id,
                           ((unsigned char)count | ((unsigned char)kind << 8)),
                           gOv002_Duel.replyValues[0]);
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (Ov002_CountActiveCardsOf(player, 0x150f, -1) && !Ov002_SlotHasEffect(player, 11, 0x150f)) {
            if (gOv002_PlayerTypes[player] == 1) {
                gOv002_Duel.dialogResult =
                    gOv002_Duel.replyValues[1] <= count / 2 ? 1 : 0;
            } else {
                Ov002_AskYesNo(0x11f);
            }
            gOv002_Duel.requestState++;
            return 0;
        }
        break;
    case 2:
        if (gOv002_Duel.dialogResult) {
            Ov002_QueueShowActiveCardEffects(player, 0x150f);
            Ov002_AddPlayerEffect(player, 0x150f, 1, 0);
            gOv002_Duel.requestState = 0;
            return 0;
        }
        break;
    }
    if (player == gOv002_DuelInfo[1]) {
        if (gOv002_Duel.replyValues[1] > count / 2) {
            Ov002_AddToDuelRecord(0x33, 1);
            Ov002_UpdateDuelRecordMax(0x34, Ov002_GetDuelRecord(0x33));
        } else {
            Ov002_SetDuelRecord(0x33, 0);
        }
    }
    return 1;
}
