#include "request.h"
#include "prompt_text.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include <stdlib.h>
#include <stdio.h>

extern int data_ov002_022cd744[];

void pc_request_text(int player, const char *text) {
    if (data_ov002_022cd744[player] == 0)
        pc_show_prompt_text(0, text, 0);
}

void pc_request_name(int player, const char *name) {
    if (data_ov002_022cd744[player])
        return;
    char plain[256], message[256];
    size_t n = 0;
    while (name && *name) {
        if (*name == '@' && name[1] >= '0' && name[1] <= '9') {
            name += 2;
        } else {
            if (n == sizeof plain - 1) {
                fputs("Name too long for duel request\n", stderr);
                abort();
            }
            plain[n++] = *name++;
        }
    }
    plain[n] = 0;
    pc_expand_text(message, DialogText_Get(0x108), "%s", plain);
    pc_request_text(player, message);
}
