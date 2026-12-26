#include "dispatch.h"
#include "commands/screen.h"
#include <string.h>
extern int data_ov002_022cd73c[], data_ov002_022cd744[];
extern u32 data_ov002_022cdc68;
extern unsigned char data_ov002_022d1a9c[];
int func_ov002_0228c330(int, PcTrigger *);
static void show(const char *text, int mode) { pc_show_prompt_text(2, text, mode); }
static int offer(PcTrigger *card, int side) {
    int preference;
    memcpy(&preference, data_ov002_022d1a9c + 0x38, sizeof preference);
    return pc_chain_response(card, side, &data_ov002_022ce288, data_ov002_022cd744, preference,
                             &data_ov002_022cdc68, func_ov002_0228c330, show);
}
static PcChain chain = {.flags = &data_ov002_022cdc68,
                        .highlight = pc_chain_highlight,
                        .dispatch = pc_chain_dispatch,
                        .offer = offer};
int func_ov002_021e3dac(void) {
    chain.local_player = data_ov002_022cd73c[1];
    return pc_build_chain(&data_ov002_022ce288, &chain);
}
int func_ov002_021e4ba8(void) {
    chain.local_player = data_ov002_022cd73c[1];
    return pc_resolve_chain(&data_ov002_022ce288, &chain);
}
