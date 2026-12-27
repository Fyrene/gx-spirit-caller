#include "board_message.h"
#include "script_data.h"
#include "script_request.h"
#include "game/scene2d.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern char *GetSystemWork(void);
extern int func_0201ab80(void);
extern int Texture_Load(void *, int, int);
extern int Script_SetSharedValue(unsigned, unsigned), Script_SetPath(int, void *);
extern u8 host_io[8192];
extern const short data_ov002_022ccd22[], data_ov002_022ccd24[];
extern char data_ov002_022cd068[];

_Static_assert(sizeof(BoardPath) == 40 &&
                   offsetof(BoardMessage, paths[BOARD_ACTIVATION]) == 0x924 + 8 &&
                   offsetof(BoardMessage, paths[BOARD_PRIMARY]) == 0xa8c + 8 &&
                   offsetof(BoardMessage, focus) == 0xc70 + 8,
               "Opening and messages must share the same paths");

int func_ov002_022b9350(BoardMessage *board) {
    (void)board;
    void *file = File_Load(data_ov002_022cd068, 4, 0);
    Texture_Load(file, -1, 11264);
    Task_Invoke(file);
    return 1;
}

/* 0201ab44 reads an unsigned field in the system work. */
static unsigned scene_variant(void) {
    unsigned v;
    memcpy(&v, GetSystemWork() + 0x8f8, 4);
    return (v >> 19) & 7;
}
void func_ov002_022b5590(BoardMessage *p) {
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
    for (int i = 0; i < 65; i++) {
        if ((int)gSharedState.unkb84 == data_ov002_022ccd22[2 * i]) {
            kind = data_ov002_022ccd24[2 * i];
            break;
        }
    }
    if (kind >= 18 && kind <= 20)
        mode = func_0201ab80();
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
    func_ov002_022b9350(p);
}
