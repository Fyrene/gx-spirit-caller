#include "effect_output.h"
int main(void) {
    for (int pass = 0; pass < 2; ++pass) {
        if (!pc_output_open()) return 1;
        for (int i = 0; i < 10; ++i)
            if (!pc_output_pump()) return 2;
        pc_output_close();
    }
    return 0;
}
