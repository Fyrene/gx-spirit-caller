#include "../../../src/overlay002/Ov002_CanActivateReversalQuiz.c"

#include "checks.h"

int check_Ov002_CanActivateReversalQuiz(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateReversalQuiz(card);
}
