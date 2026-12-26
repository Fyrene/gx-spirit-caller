#include "game/ov000_story.h"
#include "resources.h"
#include "shop/catalog.h"
#include <nitro/os_format.h>
#include <stdlib.h>

PcScriptTexts gOv000_ScriptTexts;
const char gOv000_TextOffsetsFormat[] = "BSC/SCR_Indx%s.bin";
char gOv000_PackedTextsFormat[] = "BSC/SCR_Text%s.LZ.bin";
const char gOv000_TextsFormat[] = "BSC/SCR_Text%s.bin";

/* EUR gCardData + 4 is the second pointer in the context. Switching
 * CardData_SetWork must leave this independent binding intact. */
static PcPackTables *packs;
extern char data_020c6b1c[], data_020c6b30[], data_020c6b44[];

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

void PackText_Load(int language) {
    char path[32];
    PackText_LoadNames(language);
    if (language < 0)
        return;
    OS_SPrintf(path, data_020c6b44, data_020be77c[language]);
    packs->descriptions = File_Load(path, 4, 0);
}

/* Index entries are pairs of signed byte offsets, independent of host pointers. */
static char *pack_field(int pack, int field, char *base) {
    if (!base || !packs->offsets || pack < 0 ||
        (size_t)pack >= duel_block_length(packs->offsets) / (2 * sizeof(int)))
        abort();
    int offset = packs->offsets[2 * pack + field];
    if (offset < 0 || (size_t)offset >= duel_block_length(base))
        abort();
    return base + offset;
}

char *PackText_GetName(int pack) {
    return pack_field(pack, 0, packs->names);
}

char *PackText_GetText(int pack) {
    return pack_field(pack, 1, packs->descriptions);
}
