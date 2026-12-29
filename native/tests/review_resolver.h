/* Only direct calls in the two resolver fixtures are counted. The dispatch
 * can bypass its catalogue when flag5 is set, so omit those calls entirely.
 * Keep the original key and side even if a callback rewrites its trigger. */
#include "chain.h"
#include <stdlib.h>
#include <stdio.h>
static int review_resolver(PcTrigger *t, PcTrigger *previous) {
    if (t->flag5 || !getenv("GX_TEST_RESOLVERS"))
        return pc_resolve_effect(t,previous);
    const PcEffect *e=Ov002_FindEffectRecord(t);
    unsigned mode=t->mode==2 && t->kind==0x23 ? 4u : t->mode;
    unsigned id=t->id, side=t->side;
    int result=pc_resolve_effect(t,previous);
    if (e && e->resolve!=Resolve_None)
        printf("resolved %u %u %u %u %d\n",mode,id,(unsigned)e->resolve,side,result);
    return result;
}
#define pc_resolve_effect review_resolver
