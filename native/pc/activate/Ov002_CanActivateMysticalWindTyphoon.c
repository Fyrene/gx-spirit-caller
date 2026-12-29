typedef int s32;

extern char gOv002_Chain[];
extern s32 Ov002_CanActivateWithDistinctChainIds(void *a, s32 b);

s32 Ov002_CanActivateMysticalWindTyphoon(void *a, s32 b)
{
    if (*(s32 *)(gOv002_Chain + 0x484) + 1 < 3) {
        return 0;
    }
    return Ov002_CanActivateWithDistinctChainIds(a, b) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateMysticalWindTyphoon(void *card, void *context)
{
    return Ov002_CanActivateMysticalWindTyphoon(card, context != 0);
}
