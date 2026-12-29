typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct Card { u32 id:13; u32 bit:1; u32 rest:18; };
struct State { char pad[0x5a8]; int state; unsigned int value; };
struct Data { char pad[0xb0]; u16 value; };
extern struct State gOv002_Chain;
extern struct Data gOv002_DuelRequestAndReply;
struct Count { int count; char pad[0x864]; };
extern struct Count gOv002_Duel_DeckCount[];
extern char gOv002_Duel[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int x);
extern int Card_CanBeNormalSummoned(int arg);
extern void Ov002_ShowPrompt(int a, int b);
extern void pc_request_name(int, const char *);
extern int Ov002_CountMonstersInDeck(int idx);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsCardVisible(int player, int kind, int extra);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueSendCardId(int arg0, int arg1);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_RequestNumber(int arg0, int arg1, int arg2);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
#include "dialog_text.h"
extern void pc_request_number(char out[256], const char *, int);
int Ov002_ResolveReasoning(struct Self *self) {
    char buf[0x100];

    switch (gOv002_Chain.state) {
    case 0x80: { unsigned int player;
        player = self->bit;
        if (gOv002_Duel_DeckCount[player & 1].count == 0) return 0;
        if (Ov002_CountMonstersInDeck(player) == 0) return 0x64;
        Ov002_RequestNumber(1 - self->bit, self->id, 0);
        return 0x7f; }
    case 0x7f:
        gOv002_Chain.value = gOv002_DuelRequestAndReply.value;
        pc_request_number(buf, DialogText_Get(0x130), gOv002_DuelRequestAndReply.value);
        pc_request_name(self->bit, buf);
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        return 0x7d;
    case 0x7d: { unsigned int player; char *base; unsigned int id; unsigned int flag; unsigned int offset;
        player = self->bit;
        offset = 0x868 * (player & 1);
        if (gOv002_Duel_DeckCount[player & 1].count != 0) {
            base = gOv002_Duel + offset;

            id = ((struct Card *)(base + 0x260))->id;
            flag = ((struct Card *)(base + 0x260))->bit;
            Ov002_QueueSendCardId(player, id);
            if (Ov002_IsCardVisible(player, 0xd, 0) == 0) Ov002_QueueFlipDeckTopDisplay(player);
            Ov002_QueueShowTargetAtDeckTop(player);
            if (Card_IsMonster(id) != 0 && Card_CanBeNormalSummoned(id) != 0) {
                if (gOv002_Chain.value == Card_GetLevel(id)) {
                    Ov002_SendDeckTopToGrave(player, 1, 0);
                } else {
                    if (Ov002_CountFreeMonsterZones(self->bit) != 0 && Ov002_CanSpecialSummon(self->bit) != 0 && Ov002_CanSpecialSummonCard(self->bit, id) != 0) {
                        Ov002_StartSpecialSummonAskPosition(flag, base + 0x260, 1, 0);
                    } else {
                        Ov002_SendDeckTopToGrave(player, 1, 0);
                    }
                }
            } else {
                Ov002_SendDeckTopToGrave(player, 1, 0);
                return 0x7d;
            }
        }
        return 0x7c; }
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    case 0x64:
        Ov002_ShowPrompt(self->bit, 0xd);
        return 0x63;
    case 0x63:
        Ov002_RequestShowOtherDeck(1 - self->bit);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(self->bit);
        return 0;
    }
    return 0;
}









#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReasoning)
