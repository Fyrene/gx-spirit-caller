/* Position-only quad and horizontal red ramp, no texture or ROM image. */
static int check_raster_grid(void) {
    static PcSurface surface;
    unsigned commands[] = {0x40, 1, 0x20, 0, 0x25, 0, 0x20, 31, 0x25, 0,
                           0x25, 0, 0x20, 0, 0x25, 0, 0x41};
    PcGeometryBatch batch = {.length = sizeof commands / sizeof *commands,
                             .polygon = (31 << 16) | 192,
                             .viewport = 0xbfff0000};
    for (int i = 0; i < 4; ++i)
        batch.projection[5*i] = 4096;
    for (int i = 0; i < 3; ++i)
        batch.view[4*i] = 4096;
    PcGeometryFrame frame = {.batches = &batch, .words = commands, .count = 1,
                             .length = batch.length, .depth = 32767};
    for (unsigned dx = 0; dx <= 8; dx += 1) {
        /* X runs from 64 + dx/32 to 192 + dx/32. Y spans [48,144). */
        unsigned left = (uint16_t)(dx - 2048), right = dx + 2048;
        commands[5] = left | 0x08000000u;
        commands[9] = right | 0x08000000u;
        commands[11] = right | 0xf8000000u;
        commands[15] = left | 0xf8000000u;
        size_t bad;
        CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
        unsigned x = 64 + (dx >= 2);
        CHECK(!surface.pixel[47][x].alpha && surface.pixel[48][x].alpha == 31);
        CHECK(surface.pixel[143][x].alpha == 31 && !surface.pixel[144][x].alpha);
        CHECK(!surface.pixel[96][x-1].alpha && surface.pixel[96][x+127].alpha == 31);
        CHECK(!surface.pixel[96][x+128].alpha);
        CHECK(surface.pixel[96][128].rgb555 == (dx < 2 ? 16 : 15));
        /* At column 67 the first unit of red shifts with the covered
         * span. Interpolating from fractional X misses this transition. */
        CHECK(surface.pixel[96][67].rgb555 == (dx < 2 ? 1 : 0));
    }
    puts("Subpixel grid, integer sample coverage and interpolated red ramp OK");
    return 0;
}
