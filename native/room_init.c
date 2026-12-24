#include "game/ov012_core.h"
#include "build/scene_regs.h"
#include "build/room-abi/ov012_room.c"

/* Cross-unit lifecycle checks run inside the isolated replay test. */
int check_room_init(void) {
    if (!Ov012_InitRoom()) return 0;
    Room *r=&gOv012_Room;
    if (r->shownObject!=255 || r->scrollX || r->scrollY || !r->allocator.functions ||
        r->allocator.heap!=data_02104f1c.heap || r->allocator.alignment!=4) return 0;
    if (REG_VIEWPORT!=0xbfff0000 || REG_SWAP_BUFFERS!=2 || (REG_POWCNT1&LCD_SWAP)) return 0;
    if ((REG_DISP3DCNT&0x301e)!=0x18) return 0;
    /* ShowPlanes writes the scene cache. UpdateScreens commits it to the host. */
    extern void func_ov000_021ab8f8(void);
    func_ov000_021ab8f8();
    return (REG_DISPCNT&0x1f00)==0x1200 && (REG_DB_DISPCNT&0x1f00)==0x1100;
}

/* Preserve original step ownership. Unavailable entries must be diagnosed
 * before the game interprets a null callback as completion. */
extern SharedState data_021040ac;
#define gSharedState data_021040ac
_Static_assert(__builtin_offsetof(SharedState,step)==0xb6c,"scene step");
#include "../src/overlay012/Ov012_RunRoomScene.c"
#define Ov012_StartRoom 0
#define Ov012_UpdateRoom 0
#define Ov012_FinishRoom 0
#include "../src/overlay012/gOv012_RoomSteps.c"
int room_step_available(int step) {
    return (unsigned)step<sizeof(gOv012_RoomSteps)/sizeof(*gOv012_RoomSteps) &&
        gOv012_RoomSteps[step]!=0;
}

int check_room_camera(void) {
    Room *r=&gOv012_Room;
    Ov012_InitCameras();
    CurvePath *p=r->cameraPath;
    if (!p || p->count!=32 || !p->hasTangents || gOv000_Camera!=&r->camera2 ||
        !r->camera2.unk140_9 || r->camera.unk140_9 || !r->camera.fovySin ||
        r->camera.distance!=FX(10) || r->camera.callback!=Ov012_MoveCamera) return -__LINE__;
    for (int i=0;i<32;i++) {
        Vec3 v=p->points[i].position;
        Vec3 expected=gOv012_CameraPoints.points[i%4];
        if (v.x!=expected.x || v.z!=expected.z || v.y!=FX(1)/4*i) return -__LINE__;
    }
    Ov000_ChooseCamera(&r->camera);
    Ov000_SetCameraMode(CAMERA_BY_CALLBACK);
    r->camera.timer=FX(1);
    extern void Ov000_StepCameraMove(void);
    for (int i=0;i<FX(1);i++) {
        Ov000_StepCameraMove();
        if (r->camera.timer!=FX(1)-i-1 || r->camera2.view.position.z!=FX(10)) return -__LINE__;
        Vec3 v=r->camera.view.position;
        if (!i && (v.x || v.y || v.z!=FX(10))) return -__LINE__;
        if (i==FX(1)-1 && v.y<FX(7)) return -__LINE__;
    }
    Ov000_FreePath(p);
    r->cameraPath=0;
    Ov000_ChooseCamera(0);
    return 1;
}

#include "build/room-abi/paths.c"
#include "../src/overlay012/gOv012_RoomFiles.c"
#include "build/room-abi/banks.inc"
int check_room_banks(void) {
    Room *r=&gOv012_Room;
    CellAnimation **sets[]={r->sprites,r->personSprites,r->mapButtonSprites,r->weekdaySprites};
    int counts[]={10,4,8,7};
    void **loaded[]={r->loaded,r->personLoaded,r->mapButtonLoaded,r->weekdayLoaded};
    for (int round=0;round<4;round++) {
        check_load();
        CellAnimation *seen[29];
        int used=0;
        for (int s=0;s<4;s++) {
            if (!loaded[s][0] || !loaded[s][1]) return 0;
            for (int i=0;i<counts[s];i++) {
                CellAnimation *p=sets[s][i];
                if (!p) return 0;
                for (int j=0;j<used;j++) if (seen[j]==p) return 0;
                seen[used++]=p;
            }
        }
        check_free();
        for (int s=0;s<4;s++) {
            if (loaded[s][0] || loaded[s][1]) return 0;
            for (int i=0;i<counts[s];i++) if (sets[s][i]) return 0;
        }
    }
    return 1;
}
