#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "list_owner.h"
#include "links/slot_selection.h"

int main(void) {
    LegacyEvents *events = &gOv002_Chain;
    PcTrigger outside = {0};
    unsigned pairs = 0;
    PcTrigger *saved = pc_swap_list_owner(&outside);
    assert(!Ov002_AiIsPreviousOpposingLinkTarget(0, 0));
    for (int i = 32; i < 48; i++) {
        PcTrigger *owner = events->entries + i;
        PcTrigger *prev = owner - 1;
        assert(pc_swap_list_owner(owner) == &outside);
        for (int p = 0; p < 2; p++) {
            for (int n = 0; n <= 255; n++) {
                *prev = (PcTrigger){.side = 1 - p, .target_count = n, .extra = 127};
                for (int k = 0; k < 5; k++)
                    prev->target_slots[k] = (k << 1) | p;
                for (int k = 0; k < 128; k++)
                    events->list_ring[(127+k)%128] = (((k+5)%16) << 1) | p;
                for (int j = 0; j < 16; j++) {
                    assert(Ov002_AiIsPreviousOpposingLinkTarget(p, j) == (j < n));
                    assert(!Ov002_AiIsPreviousOpposingLinkTarget(1-p, j));
                    pairs += 2;
                }
            }
        }
        assert(pc_swap_list_owner(&outside) == owner);
    }
    assert(pc_swap_list_owner(saved) == &outside);
    printf("%u linked owner checks\n", pairs);
}
