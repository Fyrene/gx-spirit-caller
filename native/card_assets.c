/* CardData_SetWork, CardData_Load and CardData_Free from src/main.
 * Keep the original release order and the language-independent load. */
#include "card_assets.h"
#ifdef GX_DIRECT
#include <nitro/mi.h>
#endif

void CardData_SetWork(DuelCardTables *work)
{
    gCardData = work;
    Fill32(0, work, sizeof *work);
}

void CardData_Load(int language)
{
    CardData_Free();
    gCardData->properties = File_Load("bin/CARD_Prop.bin", 4, 0);
    gCardData->indices = File_Load("bin/CARD_IntID.bin", 4, 0);
    gCardData->pictures = File_Load("card/CARD_5tx128_idx.bin", 4, 0);
    if (language < 0)
        return;
    gCardData->language = language;
    gCardData->name_offsets = File_Load("bin/CARD_Indx_#.bin", 4, 0);
    gCardData->names = File_Load("bin/CARD_Name_#.bin", 4, 0);
    gCardData->sort = File_Load("bin/CARD_Sort_#.bin", 4, 0);
    gCardData->dialog_offsets = File_Load("bin/DLG_Indx_#.bin", 4, 0);
    gCardData->dialog = File_Load("bin/DLG_Text_#.bin", 4, 0);
}

void CardData_Free(void)
{
    DuelCardTables *t = gCardData;
    if (t->properties) { Memory_FreeBlock(t->properties); t->properties = 0; }
    if (t->indices) { Memory_FreeBlock(t->indices); t->indices = 0; }
    if (t->pictures) { Memory_FreeBlock(t->pictures); t->pictures = 0; }
    if (t->extra) { Memory_FreeBlock(t->extra); t->extra = 0; }
    if (t->name_offsets) { Memory_FreeBlock(t->name_offsets); t->name_offsets = 0; }
    if (t->names) { Memory_FreeBlock(t->names); t->names = 0; }
    if (t->sort) { Memory_FreeBlock(t->sort); t->sort = 0; }
    if (t->dialog_offsets) { Memory_FreeBlock(t->dialog_offsets); t->dialog_offsets = 0; }
    if (t->dialog) { Memory_FreeBlock(t->dialog); t->dialog = 0; }
}
