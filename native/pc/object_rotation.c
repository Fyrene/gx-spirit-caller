#include "rotation.h"

void Object3d_MakeRotationX(int *m, int angle) {
    int s = pc_sine((unsigned)angle >> 4);
    int c;
    m[0] = 0x1000;
    m[1] = 0;
    m[2] = 0;
    c = pc_cosine((unsigned)angle >> 4);
    m[3] = 0;
    m[4] = c;
    m[5] = s;
    m[6] = 0;
    m[7] = -s;
    m[8] = c;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
}

void Object3d_MakeRotationY(int *m, int angle) {
    int s = pc_sine((unsigned)angle >> 4);
    int c = pc_cosine((unsigned)angle >> 4);
    m[0] = c;
    m[1] = 0;
    m[2] = -s;
    m[3] = 0;
    m[4] = 0x1000;
    m[5] = 0;
    m[6] = s;
    m[7] = 0;
    m[8] = c;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
}

void Object3d_MakeRotationZ(int *m, int angle) {
    int s = pc_sine((unsigned)angle >> 4);
    int c = pc_cosine((unsigned)angle >> 4);
    m[0] = c;
    m[1] = s;
    m[2] = 0;
    m[3] = -s;
    m[4] = c;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x1000;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
}
