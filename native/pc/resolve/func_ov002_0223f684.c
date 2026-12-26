/* The previous chain entry is consumed by the AI, never by the human
 * prompt (the unused argument of 0223e21c). */
#include "links/trigger_actions.h"
#include "adapter.h"

struct Self;
extern int func_ov002_0228df3c(struct Self *, struct Self *, int);
extern int data_ov002_022cd744[];

int func_ov002_0223f684(PcTrigger *self, PcTrigger *previous) {
    if (data_ov002_022cd744[self->side ^ self->flag14] == 1) {
        void *card = self, *context = previous;
        return func_ov002_0228df3c(card, context, self->id);
    }
    return func_ov002_0223f5b4(self, previous);
}

GX_RECORDS(func_ov002_0223f684, 0)
