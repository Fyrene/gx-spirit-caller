#include "game/ov000_story.h"
#include <nitro/os_format.h>
#include <stdlib.h>

PcScriptTexts gOv000_ScriptTexts;
const char gOv000_TextOffsetsFormat[] = "BSC/SCR_Indx%s.bin";
char gOv000_PackedTextsFormat[] = "BSC/SCR_Text%s.LZ.bin";
const char gOv000_TextsFormat[] = "BSC/SCR_Text%s.bin";

/* EUR gCardData + 4 is the second pointer in the context. Switching
 * CardData_SetWork must leave this independent binding intact. */
static PcPackTables *packs;
extern char data_020c6b1c[], data_020c6b30[];

void PackText_SetWork(PcPackTables *work) {
    packs = work;
    *packs = (PcPackTables){0};
}

void PackText_Free(void) {
    if (packs->offsets)
        Task_InvokeLocked(packs->offsets);
    if (packs->names)
        Task_InvokeLocked(packs->names);
    if (packs->descriptions)
        Task_InvokeLocked(packs->descriptions);
    *packs = (PcPackTables){0};
}

void PackText_LoadNames(int language) {
    char path[32];
    PackText_Free();
    if (language < 0)
        return;
    if (language >= 6)
        abort();
    const char *name = data_020be77c[language];
    OS_SPrintf(path, data_020c6b1c, name);
    packs->offsets = File_Load(path, 4, 0);
    OS_SPrintf(path, data_020c6b30, name);
    packs->names = File_Load(path, 4, 0);
}

char *PackText_GetName(int pack) {
    return packs->names + packs->offsets[pack * 2];
}
