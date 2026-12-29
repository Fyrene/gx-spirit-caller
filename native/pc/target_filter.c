#include "target_filter.h"
#include <stdio.h>
#include <stdlib.h>

/* Only the references in the two 02267fd4 literals belong to this
 * contract. Requests 8/10 pass an effect owner instead of the player. */
static const struct { int reference; TargetFilter filter; } bindings[]={
    {0x02267f40,Ov002_FilterStandbyTribute},
    {0x02267f90,Ov002_FilterStandbySpellCounter}
};

TargetFilter pc_target_filter(int kind,int reference)
{
    if (!reference) return NULL;
    if (kind==7) {
        for (size_t i=0;i<sizeof bindings/sizeof *bindings;i++)
            if (bindings[i].reference==reference) return bindings[i].filter;
    }
    pc_unknown_target_filter(kind, reference);
}

_Noreturn void pc_unknown_target_filter(int kind, int reference)
{
    fprintf(stderr,"Unbound target filter, request %d reference %08x\n",kind,(unsigned)reference);
    abort();
}

extern void Ov002_StartLocalSelection(int kind);
void pc_request_target_filter(TargetFilter filter)
{
    for (size_t i=0;i<sizeof bindings/sizeof *bindings;i++) {
        if (bindings[i].filter!=filter) continue;
        /* 022592ec shares the complete 022592b8 initialization. */
        Ov002_StartLocalSelection(7);
        gOv002_Duel.selectionFilter=bindings[i].reference;
        return;
    }
    fputs("Unregistered native target filter\n",stderr);
    abort();
}
