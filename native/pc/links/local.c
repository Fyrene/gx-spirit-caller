#include "dispatch.h"
#include "commands/screen.h"
#include <string.h>
extern int gOv002_DuelInfo[], gOv002_PlayerTypes[];
extern u32 gOv002_LinkState;
extern unsigned char gOv002_ActionMenu[];
#include "reply.h"
static void show(const char *text, int mode) { pc_show_prompt_text(2, text, mode); }
static int offer(PcTrigger *card, int side) {
    int preference;
    memcpy(&preference, gOv002_ActionMenu + 0x38, sizeof preference);
    return pc_chain_response(card, side, &gOv002_Chain, gOv002_PlayerTypes, preference,
                             &gOv002_LinkState, Ov002_AiChooseChainReply, show);
}
static PcChain chain = {.flags = &gOv002_LinkState,
                        .highlight = pc_chain_highlight,
                        .dispatch = pc_chain_dispatch,
                        .offer = offer};
int Ov002_BuildChain(void) {
    chain.local_player = gOv002_DuelInfo[1];
    return pc_build_chain(&gOv002_Chain, &chain);
}
int Ov002_ResolveChain(void) {
    chain.local_player = gOv002_DuelInfo[1];
    return pc_resolve_chain(&gOv002_Chain, &chain);
}
