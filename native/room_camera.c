#include "game/ov000_story.h"
Camera *gOv000_Camera;
Camera gOv000_DefaultCamera;
extern short data_020bef80[4096][2];
#undef SINE
#undef COSINE
#define SINE(a) data_020bef80[(a) >> 4][0]
#define COSINE(a) data_020bef80[(a) >> 4][1]
#include "build/room_camera.inc"
#include "../src/overlay000/Ov000_ApplyCameraAngles.c"
#include "../src/overlay000/Ov000_StepCameraMove.c"
