#include "../../../src/overlay002/Ov002_CanActivateAmazonessArchers.c"

#include "checks.h"

int check_Ov002_CanActivateAmazonessArchers(void *card, void *context)
{
    return Ov002_CanActivateAmazonessArchers(card, context != 0);
}
