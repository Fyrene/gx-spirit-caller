#include "posture.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];

extern int Card_AllowsSpecialSummonResponse(int a);
extern void Ov002_AskForCardPosition(int p, unsigned int b, unsigned int c);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern int Ov002_TributeOwnSlots(int a, int b);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int a);
extern int Ov002_RunSummonResponseEvent(int a);
extern int Ov002_RunSpecialSummonPlacement(void);
int Ov002_RunSelectedSpecialSummon(void) {
    Ov002Selection *s = &gOv002_Selection;
    switch (s->phase) {
    case 0:
        if (s->mode == 2) {
            if (gOv002_PlayerTypes[s->player] == 1)
                gOv002_Duel.dialogResult =
                    Ov002_AiChooseSummonPosition(s->player, s->card, s->active, s->count, s->list, 1);
            else
                Ov002_AskForCardPosition(0xf7, s->index, s->active);
        }
        gOv002_Selection.phase++;
        return 0;
    case 1: {
        int mask;
        int i;
        if (s->mode == 2) {
            s->mode = gOv002_Duel.dialogResult;
            if (s->mode == 0)
                s->active = 1;
        }
        if (s->active)
            Ov002_QueueCommand((s->player ? 0x8000 : 0) | 0x60, s->card, s->mode, 6);
        mask = 0;
        s->distinct = 0;
        for (i = 0; i < s->count; i++) {
            Ov002_QueueCommand((u16)(((s->list[i] & 0xff) ? 0x8000 : 0) | 0x4a),
                               (unsigned char)(s->list[i] >> 8), 0, 0);
            if (i == 0 || s->list[i] != s->list[i - 1])
                s->distinct++;
        }
        for (i = 0; i < s->count; i++) {
            u16 v = s->list[i];
            mask |= 1 << (((v >> 8) & 0xff) + ((int)(unsigned char)v << 4));
        }
        Ov002_TributeOwnSlots(s->player, mask);
        gOv002_Selection.phase++;
        return 0;
    }
    case 2: {
        u16 amount;

        if (s->savedCard == 0x1578 || s->savedCard == 0x1a92) {
            Ov002_AddPlayerEffect(s->player, (u16)s->card, 1, 0);
            s->player ^= 1;
        }
        amount = 0;
        switch (s->card) {
        case 0x18b4: {
            int v = gOv002_Selection.list[0] * 700;
            if (v > 0xffff)
                v = 0xffff;
            amount = (u16)v;
            break;
        }
        }
        {
            int side = s->player;
            int slot = s->slot;
            int flag = s->active;
            int kind = s->mode;
            Ov002_QueueCommand(
                0x2d,
                (u16)((side & 1) | ((slot & 31) << 1) | 0x40 | ((flag & 1) << 14) | ((kind & 1) << 15)),
                (u16)s->index, amount);
        }
        if (Card_AllowsSpecialSummonResponse(s->card))
            gOv002_Selection.phase = 3;
        else
            gOv002_Selection.phase = 8;
        return 0;
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return Ov002_RunSummonResponseEvent(0x21);
    default:
        if (Ov002_RunSpecialSummonPlacement()) {
            switch (s->card) {
            case 0x112e:
            case 0x128c:
            case 0x196b:
            case 0x196c:
            case 0x196d:
            case 0x196e:
                Ov002_QueueDeckShuffle(s->player);
            }
            return 1;
        }
        return 0;
    }
}
