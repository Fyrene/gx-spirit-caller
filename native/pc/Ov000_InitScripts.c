/* Starts the scripts: empties their state, loads their texts, and gives the names of cards and
 * packs their memory. */
#include <nitro/mi.h>

#include "game/ov000_story.h"
#include "story_code.h"

static DuelCardTables scriptCards;
static PcPackTables scriptPacks;
void Ov000_InitScripts(void) {
    pc_load_script_index();
    pc_load_story_rewards();
    Fill32(0, &gOv000_Script, sizeof(Script));
    Ov000_LoadScriptTexts(gSave.language);
    Ov000_InitPortraits();
    pc_bind_card_tables(&scriptCards);
    PackText_SetWork(&scriptPacks);
    data_ov000_021c8c40.state.isDone = 1;
}
