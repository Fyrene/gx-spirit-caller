#include "stats.h"
extern unsigned int Ov002_Random(unsigned int x);

int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attack, int defense) {
    int list[11];
    Ov002CardStats info;
    int best = -1;
    int result = -1;
    int i, shift, j, temp, slot, value;
    int count = 0;
    shift = player << 4;
    for (i = 0; i <= 4; i++) {
        if (mask & (1 << shift)) {
            list[count] = i;
            count++;
        }
        shift++;
    }
    for (i = count - 1; i > 0; i--) {
        j = Ov002_Random(i + 1);
        temp = list[i];
        list[i] = list[j];
        list[j] = temp;
    }
    i = 0;
    if (count > 0) {
        do {
            slot = list[i];
            value = 0;
            Ov002_AiGetMonsterStats(player, slot, &info);
            if (attack && defense) {
                value = info.attack > info.defense ? info.attack : info.defense;
            } else if (attack) {
                value = info.attack;
            } else if (defense) {
                value = info.defense;
            }
            if (best < 0) {
                result = slot;
                best = value;
            } else {
                int better = 0;
                if (attack > 0 && value > best)
                    better = 1;
                if (attack < 0 && value < best)
                    better = 1;
                if (defense > 0 && value > best)
                    better = 1;
                if (defense < 0 && value < best)
                    better = 1;
                if (better) {
                    if (attack > 0)
                        best = value > best ? value : best;
                    if (attack < 0)
                        best = value < best ? value : best;
                    if (defense > 0)
                        best = value > best ? value : best;
                    result = slot;
                    if (defense < 0)
                        best = value < best ? value : best;
                }
            }
            i++;
        } while (i < count);
    }
    return result;
}
