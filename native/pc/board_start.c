#include "board_message.h"
#include "script_data.h"
#include "script_request.h"
#include "game/scene2d.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "game/system_work.h"
extern int Story_GetDuelEffectVariant(void);
extern int Texture_Load(void *, int, int);
extern int Script_SetSharedValue(unsigned, unsigned), Script_SetPath(int, void *);
extern u8 host_io[8192];
#include "game/ov002_effect_set.h"
extern char gOv002_MiniMonsterPalettePath[];

_Static_assert(sizeof(BoardPath) == 40 &&
                   offsetof(BoardMessage, paths[BOARD_ACTIVATION]) == 0x924 + 8 &&
                   offsetof(BoardMessage, paths[BOARD_PRIMARY]) == 0xa8c + 8 &&
                   offsetof(BoardMessage, focus) == 0xc70 + 8,
               "Opening and messages must share the same paths");

int Ov002_LoadMiniMonsterPalette(BoardMessage *board) {
    (void)board;
    void *file = File_Load(gOv002_MiniMonsterPalettePath, 4, 0);
    Texture_Load(file, -1, 11264);
    Memory_Free(file);
    return 1;
}

/* 0201ab44 reads an unsigned field in the system work. */
static unsigned scene_variant(void) {
    unsigned v;
    memcpy(&v, (char *)GetSystemWork() + 0x8f8, 4);
    return (v >> 19) & 7;
}
void Ov002_InitDuelEffects(BoardMessage *p) {
    memset(p, 0, sizeof *p);
    host_io[1] |= 1;
    for (int i = 0; i < 2; i++) {
        p->scripts[i] = Script_Open(duel_script_header(i));
        if (!Script_Start(p->scripts[i]))
            abort();
    }
    int kind = 12, mode = 0;
    /* The EUR symbols are two halfwords apart, at the key and value
     * columns of the same record table. */
    for (int i = 0; i < OV002_EFFECT_SET_COUNT; i++) {
        if ((int)gSharedState.unkb84 == gOv002_DuelEffectSetByField[i].field) {
            kind = gOv002_DuelEffectSetByField[i].set;
            break;
        }
    }
    if (kind >= 18 && kind <= 20)
        mode = Story_GetDuelEffectVariant();
    else if (kind >= 12 && kind <= 14)
        mode = scene_variant();
    Script_SetSharedValue(6, kind);
    Script_SetSharedValue(7, mode);
    Script_SetSharedValue(4, gSave.language);
    for (unsigned i = 0; i < sizeof p->paths / sizeof p->paths[0]; i++) {
        p->paths[i].id = -1;
        Script_SetPath(i, p->paths[i].name);
    }
    for (int i = 0; i < 3; i++)
        p->ids[0][i] = p->ids[1][i] = -1;
    p->first = p->second = p->card_id = -1;
    p->enabled = 1;
    p->focus = 62;
    for (int i = 0; i < 2; i++)
        p->active[i] = p->previous[i] = (BoardCard){.side = i, .slot = 31};
    Ov002_LoadMiniMonsterPalette(p);
}
