/* Observe argument forwarding only. The seven observers identify their
 * EUR targets. Compare this trace to ROM literals with review_end.py. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int calls, result;
static int record(unsigned target, unsigned first, unsigned second)
{
    printf("%08x %u %u\n", target, first, second);
    calls++;
    return result;
}
int Ov002_ScanPlayerMonsterEffects(int p,int c) { return record(0x02262fd0,p,c); }
int Ov002_ScanBothMonsterEffects(int p,int c) { return record(0x022630b0,p,c); }
int Ov002_ScanBothBackRowEffects(int c) { return record(0x02263298,c,0); }
int Ov002_TriggerEndPhaseGraveEffect(int p,int c) { return record(0x022633a0,p,c); }
int Ov002_TriggerEndPhaseNeosFusions(int p,int c) { return record(0x02263c64,p,c); }
int Ov002_ReturnEndPhaseMonsters(uint32_t p,uint16_t c) { return record(0x02263dec,p,c); }
int Ov002_DestroyEndPhaseMonsters(uint32_t p,int c) { return record(0x02263f04,p,c); }

#define ENTRY(id) do { \
    extern int func_ov002_##id(int); \
    calls=0; \
    printf(#id " "); \
    if (func_ov002_##id(player)!=result || calls!=1) return EXIT_FAILURE; \
} while (0);

int main(void)
{
    for (int player=0; player<=1; ++player) {
        result=player ? -77 : 139;
        ENTRY(02263428)
        ENTRY(0226343c)
        ENTRY(02263450)
        ENTRY(02263464)
        ENTRY(02263478)
        ENTRY(0226348c)
        ENTRY(0226349c)
        ENTRY(022634b0)
        ENTRY(022634c4)
        ENTRY(022634d8)
        ENTRY(022634ec)
        ENTRY(02263500)
        ENTRY(02263900)
        ENTRY(02263914)
        ENTRY(02263928)
        ENTRY(0226393c)
        ENTRY(02263dcc)
        ENTRY(02263ddc)
        ENTRY(02263edc)
        ENTRY(02263ef0)
        ENTRY(02263ff4)
        ENTRY(02264008)
        ENTRY(0226401c)
        ENTRY(0226407c)
        ENTRY(02264090)
        ENTRY(022640a4)
        ENTRY(022640b8)
        ENTRY(022640cc)
        ENTRY(022640e0)
        ENTRY(02264750)
        ENTRY(02264764)
        ENTRY(02264778)
        ENTRY(0226478c)
        ENTRY(022647a0)
        ENTRY(022647b4)
        ENTRY(02264988)
        ENTRY(0226499c)
        ENTRY(022649b0)
        ENTRY(022649c4)
        ENTRY(022649d8)
        ENTRY(022649ec)
    }
    return EXIT_SUCCESS;
}
