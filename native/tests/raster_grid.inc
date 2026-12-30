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
        /* The two vertex colors are 0 and 63 in the interpolator.
         * At column 67, 3 * 63 / 128 rounds to 1 (RGB555 red 0).
         * The first RGB555 red 1 moves from column 68 to 69. */
        CHECK(surface.pixel[96][68].rgb555 == (dx < 2 ? 1 : 0));
        for (unsigned i = 0; i < 128; ++i) {
            unsigned red6 = (63 * i + 64) / 128;
            CHECK(pc_channel6(surface.pixel[96][x + i], 0) == red6);
        }
    }
    /* A 26-column ramp from red 0 to 63. After 13 float steps
     * the interpolator holds 31.499998, just below the half tie.
     * A direct double interpolation would round 31.5 up to 32. */
    commands[5] = 0x0800f800;
    commands[9] = 0x0800fb40;
    commands[11] = 0xf800fb40;
    commands[15] = 0xf800f800;
    size_t bad;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(pc_channel6(surface.pixel[96][77], 0) == 31);
    CHECK(pc_channel6(surface.pixel[96][78], 0) == 34);
    /* Y=3673, W=4769 projects to 353/16 in the float viewport.
     * With a double reciprocal it snaps to 352/16, exposing row 22. */
    batch.projection[15] = 4769;
    frame.w_buffer = 1;
    commands[5] = 0x0e59f800;
    commands[9] = 0x0e590800;
    commands[11] = 0xf8000800;
    commands[15] = 0xf800f800;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(!surface.pixel[22][128].alpha && surface.pixel[23][128].alpha == 31);
    CHECK(surface.depth[23][128] == 4769);
    /* Trapezoid crossing the left and top planes. At the left plane
     * the red fractions are 2/5 above and 1/4 below. At the top plane
     * 63 * (3/5 * 2/5 + 2/5 * 1/4) rounds to 21. Y first gives 22. */
    batch.projection[15] = 2048;
    commands[5] = 0x1000f000;
    commands[9] = 0x10000400;
    commands[11] = 0xfc000400;
    commands[15] = 0xfc00f400;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(pc_channel6(surface.pixel[0][0], 0) == 21);
    CHECK(surface.depth[0][0] == 2048 && !surface.pixel[144][0].alpha);
    puts("Subpixel grid, integer sample coverage and interpolated red ramp OK");
    return 0;
}

/* Intersecting coplanar faces. Opaque priority follows projected Y
 * bounds, then submission order. A crossed quad has no reverse span. */
static int check_face_order(void) {
    unsigned words[] = {
        0x40, 1, 0x20, 31, 0x25, 0x0800f800, 0x25, 0x08000800,
        0x25, 0xf8000800, 0x25, 0xf800f800, 0x41,
        0x40, 1, 0x20, 992, 0x25, 0x0800f800, 0x25, 0x08000800,
        0x25, 0xfc000800, 0x25, 0xfc00f800, 0x41
    };
    PcGeometryBatch batch = {.length = sizeof words / sizeof *words,
                             .polygon = (31 << 16) | 192, .viewport = 0xbfff0000};
    for (int i = 0; i < 4; ++i)
        batch.projection[5*i] = 4096;
    for (int i = 0; i < 3; ++i)
        batch.view[4*i] = 4096;
    PcGeometryFrame frame = {.batches = &batch, .words = words, .count = 1,
                             .length = batch.length, .depth = 32767, .manual_sort = 1};
    static PcSurface surface;
    size_t bad;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 992);
    CHECK(surface.depth[96][128] == (16383u << 9));
    words[22] = words[9];
    words[24] = words[11];
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 31);
    batch.length = frame.length = 13;
    words[5] = 0x08000400;
    words[7] = 0x0800fc00;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(!surface.pixel[54][128].alpha && surface.pixel[120][128].alpha == 31);
    /* Before grid snapping, at y=96 the middle vertex (x=128+1/32)
     * lies right of the long edge (x=128+1/48). Snapping moves it
     * left of that edge. The original winding leaves this span empty. */
    batch.length = frame.length = 11;
    words[1] = 0;
    words[5] = 0x00200000;
    words[7] = 0x00000001;
    words[9] = 0xffc00002;
    words[10] = 0x41;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(!surface.pixel[96][128].alpha);
    return 0;
}
