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

/* Release the script-owned allocations before either shared scene closes. */
void pc_release_story_script(void) {
    Ov000_FreeScript();
    if (gOv000_Script.state.text) {
        Task_InvokeLocked(gOv000_Script.state.text);
        gOv000_Script.state.text = 0;
    }
    for (int i = 0; i < PORTRAITS; ++i)
        Ov000_FreePortrait(&gOv000_Portraits[i]);
    Ov000_FreeScriptTexts();
}
