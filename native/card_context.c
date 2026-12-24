// Keep the original card table offset while widening the two text pointers.
// The following ID map moves from +0x34 to +0x38 on x64.
#include <stddef.h>
#include "card_context.h"
_Static_assert(offsetof(struct GameText,offsets)==0x18 && offsetof(struct GameText,properties)==0x30 && offsetof(struct GameText,ids)==0x38,"card ABI");
static struct GameText context;
struct GameText *data_0219a93c=&context;
void card_bind_tables(uint16_t *ids,uint32_t (*properties)[2]) {
    context.ids=ids;
    context.properties=properties;
}
uint16_t func_0202b0b4(int id) {
    return id>=4000 && id<7040 ? context.ids[id-4000]:0;
}

#include <string.h>
#include <stdlib.h>
static const uint32_t *name_offsets;
static const char *card_names;
void card_clear_names(void) { name_offsets=NULL; card_names=NULL; }
int card_bind_names(const uint32_t *offsets,size_t length,const char *names,size_t bytes) {
    if (!offsets || !names || length<1460*8) return 0;
    for (unsigned i=0;i<1460;i++) {
        size_t start=offsets[2*i];
        if (start>=bytes || !memchr(names+start,0,bytes-start)) return 0;
    }
    name_offsets=offsets;
    card_names=names;
    return 1;
}
// 0202b100 indexes a pair of offsets with the internal ID. Native
// callers must retain the full pointer returned here.
const char *func_0202b100(int id) {
    if (!card_names || !context.ids) abort();
    unsigned k=func_0202b0b4(id);
    if (k>=1460) abort();
    return card_names+name_offsets[k*2];
}

int card_bind_dialog(const uint32_t *index,size_t length,char *text,size_t bytes) {
    if (!index || !text || !length || length%4) return 0;
    for (size_t i=0;i<length/4;i++) {
        if (index[i]>=bytes || !memchr(text+index[i],0,bytes-index[i])) return 0;
    }
    context.table_10=index;
    context.base_14=text;
    context.dialog_count=length/4;
    return 1;
}
