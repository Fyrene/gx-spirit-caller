#pragma once
#include <stdint.h>
typedef struct {
    uint16_t pixel[192][256];
} PcScreen;
int pc_scan_sub(PcScreen *);
