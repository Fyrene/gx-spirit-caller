#include <nitro/os_format.h>

#include <stdlib.h>
/* EUR pointers at 020b59e0 and 020b5b30. The final clerk uses OT in slot six. */
typedef struct { const char *w[3]; } Hdr3_t;
typedef struct { const char *w[20]; } Tbl20_t;
static const Hdr3_t header = {{"TOME", "SEIKO", "SEIKO"}};
static const Tbl20_t table = {{
    "SHOP_NO","1ST","ARRIVE","NEW_PACK","SHIP","SM","U","PRE_LIST","PRE_CARD","GETOUT",
    "SHOP_NO","1ST","ARRIVE","NEW_PACK","SHIP","SM","OT","PRE_LIST","PRE_CARD","GETOUT"
}};
extern char gStoreCommonScriptPathFormat[], gStoreScriptPathFormat[];
extern int Store_GetClerk(void);

void Store_GetScriptPath(int a0, char *a1) {
    struct {
        Hdr3_t header;
        Tbl20_t table;
    } local;
    int r7 = Store_GetClerk();

    if ((unsigned)a0 >= 10 || (a0 && (r7 < 1 || r7 > 3))) abort();
    local.header = header;
    local.table = table;

    if (a0 == 0) {
        OS_SPrintf(a1, gStoreCommonScriptPathFormat, local.table.w[a0]);
    } else {
        int idx = (r7 == 3) ? 10 : 0;
        OS_SPrintf(a1, gStoreScriptPathFormat, local.header.w[r7 - 1], local.table.w[a0 + idx]);
    }
}
