#pragma once
#include "scanout.h"

/* One native video thread. A presentation borrows a coherent list/OAM
 * pair until the next submission or VBlank. No scene owns a timebase. */
const PcGeometryFrame *pc_geometry_for_scan(const uint8_t **main_oam);
int pc_scan_main_oam(PcSurface *geometry, const uint8_t *oam);
int pc_video_present(PcSurface *main_screen, PcScreen *sub_screen, size_t *bad_word,
                     int draw_geometry);
void pc_advance_logical_frame(void);
