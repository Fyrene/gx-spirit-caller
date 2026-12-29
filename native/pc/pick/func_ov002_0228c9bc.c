#include "target.h"
#include "game/ov002_duel.h"
extern int Card_GetAttack(int unused0);
/* This caller passes the card ID in r0; the existing definition ignores it. */
extern int Card_GetDefence(int id);
int Ov002_AiPickHandCardByStats(int a, TargetFilter callback, int x, int y) {
    const Ov002Player *player = &gOv002_Duel.players[a & 1];
    unsigned int i;
    int id;
    const Ov002CardWord *entry;
    int best = -1;
    int result = -1;

    i = 0;
    if (i < player->handCount) {

        entry = player->hand;
        do {
            if (callback(a, 11, i)) {
                id = entry->id;
                int value = 0;
                if (x && y) {
                    int first = Card_GetAttack(id);
                    if (first > Card_GetDefence(id))
                        value = Card_GetAttack(id);
                    else
                        value = Card_GetDefence(id);
                } else if (x) {
                    value = Card_GetAttack(id);
                } else if (y) {
                    value = Card_GetDefence(id);
                }
                if (best < 0) {
                    best = value;
                    result = i;
                } else {
                    int update = 0;
                    if (x > 0 && value > best)
                        update = 1;
                    if (x < 0 && value < best)
                        update = 1;
                    if (y > 0 && value > best)
                        update = 1;
                    if (y < 0 && value < best)
                        update = 1;
                    if (update) {
                        if (x > 0 && value > best)
                            best = value;
                        if (x < 0 && value < best)
                            best = value;
                        result = i;
                        if (y > 0 && value > best)
                            best = value;
                        if (y < 0) {
                            best = value < best ? value : best;
                        }
                    }
                }
            }
            entry++;
            i++;
        } while (i < player->handCount);
    }
    return result;
}
