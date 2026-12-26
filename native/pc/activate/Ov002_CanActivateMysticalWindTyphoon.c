typedef int s32;

extern char data_ov002_022ce288[];
extern s32 func_ov002_0220dd34(void *a, s32 b);

s32 Ov002_CanActivateMysticalWindTyphoon(void *a, s32 b)
{
    if (*(s32 *)(data_ov002_022ce288 + 0x484) + 1 < 3) {
        return 0;
    }
    return func_ov002_0220dd34(a, b) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateMysticalWindTyphoon(void *card, void *context)
{
    return Ov002_CanActivateMysticalWindTyphoon(card, context != 0);
}
