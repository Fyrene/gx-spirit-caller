#include "../../../src/overlay002/Ov002_CanActivateAbyssalDesignator.c"

#include "checks.h"

int check_Ov002_CanActivateAbyssalDesignator(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateAbyssalDesignator(card);
}
