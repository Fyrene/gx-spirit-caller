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
extern char gPackIndexPathFormat[], gPackNamesPathFormat[], gPackTextPathFormat[];

void PackText_SetWork(PcPackTables *work) {
    packs = work;
    *packs = (PcPackTables){0};
}

void PackText_Free(void) {
    if (packs->offsets)
        Memory_FreeBlock(packs->offsets);
    if (packs->names)
        Memory_FreeBlock(packs->names);
    if (packs->descriptions)
        Memory_FreeBlock(packs->descriptions);
    *packs = (PcPackTables){0};
}

void PackText_LoadNames(int language) {
    char path[32];
    PackText_Free();
    if (language < 0)
        return;
    if (language >= 6)
        abort();
    const char *name = gLanguageSuffixes[language];
    OS_SPrintf(path, gPackIndexPathFormat, name);
    packs->offsets = File_Load(path, 4, 0);
    OS_SPrintf(path, gPackNamesPathFormat, name);
    packs->names = File_Load(path, 4, 0);
}

void PackText_Load(int language) {
    char path[32];
    PackText_LoadNames(language);
    if (language < 0)
        return;
    OS_SPrintf(path, gPackTextPathFormat, gLanguageSuffixes[language]);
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
