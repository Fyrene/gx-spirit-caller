/* Read the EUR sublabel in its own unit, like 022bd9c0. Distinct extern
 * names in one C unit do not express overlapping storage to optimizers. */
#include <string.h>
extern char data_ov002_022d016c[];
int review_spell_read(void) {
    int value;
    memcpy(&value, data_ov002_022d016c + 0xdc, sizeof value);
    return value;
}
