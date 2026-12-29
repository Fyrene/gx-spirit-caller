#pragma once
#include "script_motion.h"
#include "script_lifecycle.h"
typedef struct {
    PcScriptState state;
    PcMotionVector eye, target, up, offset;
    PcMotionState move_eye, move_target, move_offset;
    short priority, alpha;
    unsigned short color;
    unsigned short active : 1, visible : 1;
} PcCameraScript;
int Script_SetBillboardMatrix(const int matrix[12]);
const int *pc_script_camera_matrix(void);
int pc_update_camera(PcCameraScript *, const PcScriptPools *);
int pc_allocate_cameras(int);
