#include "game/ov000_core.h"

int SysWork_CanSleep(void) {
    if (SysWork_GetPartOfDay() != 2)
        return 0;
    return !SYSTEM_WORK()->staysUp;
}
