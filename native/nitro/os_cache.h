#pragma once
#ifdef GX_DIRECT
void DC_FlushRange(const void *, unsigned);
#define DC_StoreRange DC_FlushRange
#else
#define DC_FlushRange(p,n) ((void)0)
#define DC_StoreRange(p,n) ((void)0)
#endif
