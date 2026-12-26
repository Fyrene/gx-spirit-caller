#include "summon.h"
#include "fusion.h"
#include "game/ov002_duel.h"
#include <string.h>

int func_02030b84(int);
int func_02031684(int);
void func_ov002_0223b584(void);
int func_ov002_0223b5cc(int, int);

int func_ov002_0223bcb4(int id, int count, int *entries) {
    if (!func_02030b84(id))
        return 0;
    pc_fusion_work.id = id;
    pc_fusion_work.count = count;
    pc_fusion_work.forbid_substitute = !func_02031684(id);
    pc_fusion_work.value = 0;
    func_ov002_0223b584();
    for (int i = 0; i < pc_fusion_work.count; i++) {
        Ov002CardWord card;
        memcpy(&card, &entries[i], sizeof card);
        int copy = card.index * 2 + card.player;
        if (!func_ov002_0223b5cc(data_ov002_022cf16c.records[copy].id, 2))
            return 0;
    }
    if (pc_fusion_work.id == 0x1a4e && data_ov002_022ce93c[0] && !pc_fusion_work.value)
        return 0;
    return 1;
}
