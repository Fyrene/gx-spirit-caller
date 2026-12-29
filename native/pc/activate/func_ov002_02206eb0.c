extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern char data_ov002_022d016c[];

int Ov002_CanActivateWithAllFiveDarkScorpions(void *arg0) {
    if (*(unsigned short *)((char *)arg0 + 0) == 0x16A3) {
        if (*(int *)(data_ov002_022d016c + 0xCEC) != (*(unsigned short *)((char *)arg0 + 2) & 1)) {
            return 0;
        }
        if ((unsigned int)*(int *)(data_ov002_022d016c + 0xCF8) > 3U) {
            return 0;
        }
    }
    if (Ov002_CountFaceUpCardsOf((*(unsigned short *)((char *)arg0 + 2) & 1), 0x1532) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf((*(unsigned short *)((char *)arg0 + 2) & 1), 0x161E) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf((*(unsigned short *)((char *)arg0 + 2) & 1), 0x1656) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf((*(unsigned short *)((char *)arg0 + 2) & 1), 0x1685) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf((*(unsigned short *)((char *)arg0 + 2) & 1), 0x1686) != 0) {
        return 2;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateWithAllFiveDarkScorpions(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithAllFiveDarkScorpions(card);
}
