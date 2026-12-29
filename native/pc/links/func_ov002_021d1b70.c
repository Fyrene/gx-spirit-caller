#include "command_queue.h"
extern PcCommandQueue gOv002_CommandQueue;
extern void Ov002_SeekMarkerStub(void);
extern int Ov002_IsAtEndOfStoredCommandsStub(void);
extern void Ov002_AdvanceStoredCommandStub(void);
#include "record.h"

void Ov002_CommandSeekMarker(void) {
    u16 f2 = gOv002_CommandQueue.current.kind;
    Ov002_SeekMarkerStub();
    if (Ov002_IsAtEndOfStoredCommandsStub() != 0)
        goto shared;
    for (;;) {
        struct Rec4x16 *p;
        Ov002_AdvanceStoredCommandStub();
        p = Ov002_GetStoredCommandStub();
        if (p->f0 == 0x63) {
            p = Ov002_GetStoredCommandStub();
            if (f2 == p->f1) {
                gOv002_CommandQueue.active = 0;
                return;
            }
        }
        if (Ov002_IsAtEndOfStoredCommandsStub() != 0)
            break;
    }
shared:
    Ov002_SeekMarkerStub();
    gOv002_CommandQueue.active = 0;
}
