/* The previous chain entry is consumed by the AI, never by the human
 * prompt (the unused argument of 0223e21c). */
#include "links/trigger_actions.h"
#include "adapter.h"

struct Self;
extern int Ov002_AiChooseEffectTarget(struct Self *, struct Self *, int);
extern int gOv002_PlayerTypes[];

int Ov002_ChooseFieldTarget(PcTrigger *self, PcTrigger *previous) {
    if (gOv002_PlayerTypes[self->side ^ self->flag14] == 1) {
        void *card = self, *context = previous;
        return Ov002_AiChooseEffectTarget(card, context, self->id);
    }
    return Ov002_ChoosePlayerFieldTarget(self, previous);
}

GX_RECORDS(Ov002_ChooseFieldTarget, 0)
