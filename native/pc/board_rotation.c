#include "rotation.h"
#include "nitro/fx_mtx.h"
#include "nnsys/g2d.h"
extern unsigned char gOv002_BoardOamManager[];
extern int gOv002_CardRotationAffines[];

/* 0229d258 reads the quarter and three-quarter turns at 020bff80
 * and 020c1f80. The two matrices occupy consecutive affine slots. */
void Ov002_PrepareCardRotations(void)
{
    struct Mtx22 matrix;
    for (unsigned i = 0; i < 2; ++i) {
        unsigned angle = 1024 + i * 2048;
        MTX_Rot22_(&matrix, pc_sine(angle), pc_cosine(angle));
        gOv002_CardRotationAffines[i] = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, &matrix);
    }
}
