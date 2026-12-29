#pragma once
/* The original EUR provider at 0229cd44 returns zero. Both callers expect
   a record pointer and consult 0229cd54 before asking for one. */
struct Rec4x16 {
    unsigned short f0, f1, f2, f3;
};
struct Rec4x16 *Ov002_GetStoredCommandStub(void);
