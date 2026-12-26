#pragma once
#include <stdint.h>
#include "raster.h"
typedef struct {
    uint16_t pixel[192][256];
} PcScreen;
int pc_scan_sub(PcScreen *);
int pc_scan_main(PcSurface *);

typedef struct {
    PcScreen upper, lower;
} PcDisplay;
void pc_reset_display(void);
void pc_queue_display(const PcSurface *main_screen, const PcScreen *sub_screen, int main_on_top);
const PcDisplay *pc_visible_display(void);
