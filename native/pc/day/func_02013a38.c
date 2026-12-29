/* SysWork_StartDayAtTimeZero: 3-call helper — initialises subsystems, returns
 * SysWork_SetTime(0). Style B with r3-spill push.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    SysWork_GetTime
 *     bl    SysWork_StartNewDay
 *     mov   r0, #0x0
 *     bl    SysWork_SetTime
 *     ldmia sp!, {r3, pc}
 */

#include "day.h"

void SysWork_StartDayAtTimeZero(void) {
    SysWork_GetTime();
    SysWork_StartNewDay();
    SysWork_SetTime(0);
}
