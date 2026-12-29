#include "rotation.h"
#include "phase_names.h"
#include "records.h"
#include "nnsys/g2d.h"
void Ov002_PrepareCardRotations(void);
extern unsigned char gOv002_BoardOamManager[], host_oam[];
extern int gOv002_CardRotationAffines[];
static int check_rotations(void) {
    FILE *f = fopen("build/duel-fx.bin", "rb");
    REQUIRE(f);
    for (unsigned angle = 0; angle < 4096; angle++) {
        short pair[2];
        REQUIRE(fread(pair, sizeof pair, 1, f) == 1);
        REQUIRE(pair[0] == pc_sine(angle) && pair[1] == pc_cosine(angle));
    }
    fclose(f);
    REQUIRE(duel_records_load("build/duel-records.bin"));
    for (int i = 0; i < 6; i++) {
        REQUIRE(memchr(gOv002_PhaseLabelNames.v[i], 0, 4) && *gOv002_PhaseLabelNames.v[i]);
        REQUIRE(memchr(gOv002_StatusPhaseNames.v[i], 0, i == 5 ? 4 : 8) && *gOv002_StatusPhaseNames.v[i]);
    }
    REQUIRE(gOv002_StatusPhaseNames.v[2] == gOv002_StatusPhaseNames.v[4]);
    NNS_G2dInitOamManagerModule();
    for (int screen = 0; screen < 2; screen++) {
        void *m = gOv002_BoardOamManager;
        REQUIRE(NNS_G2dGetNewOamManagerInstance(m, 0, 128, 0, 2, screen));
        Ov002_PrepareCardRotations();
        REQUIRE(!gOv002_CardRotationAffines[0] && gOv002_CardRotationAffines[1] == 1);
        NNS_G2dApplyOamManagerToHW(m);
        const short expected[] = {0, 256, -256, 0, 0, -256, 256, 0};
        for (int i = 0; i < 8; i++)
            REQUIRE(!memcmp(host_oam + 1024 * screen + 8 * i + 6, &expected[i], 2));
    }
    puts("EUR 4096 rotation pairs, both OAM engines and 12 phase names OK");
    return 0;
}
