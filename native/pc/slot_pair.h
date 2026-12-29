#ifndef GX_PC_SLOT_PAIR_H
#define GX_PC_SLOT_PAIR_H

/* EUR 021b3958 returns an unsigned halfword or 0xffff. Only the low
 * sixteen return bits are defined by the host ABI for this provider. */
unsigned short Ov002_GetCaptureSource(int player, int slot);

unsigned short Ov002_FindAttachedUnion(int player, int slot, int active_only);

#endif
