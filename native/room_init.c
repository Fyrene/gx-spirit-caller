#define gSharedState data_021040ac
#define gSave data_02104f4c
#include "game/ov012_core.h"
#include "replay_keys.h"
_Static_assert(__builtin_offsetof(SharedState,result)==0x3c &&
               __builtin_offsetof(SharedState,choice)==0x40 &&
               __builtin_offsetof(SharedState,music)==0xb7c &&
               __builtin_offsetof(Keys,pressed)==__builtin_offsetof(Keys,held)+2,"room ABI");
#include "build/scene_regs.h"
extern void map_active(void *,int),map_tick(void *,int),map_set_frame(void *,unsigned);
#define CellAnimation_SetActive map_active
#define CellAnimation_SetFrame map_set_frame
#define NNS_G2dTickCellAnimation map_tick
/* The interpreter owns a table index at SysWork+0x810. In particular
 * the next scene at +4 must never become the upper half of a pointer. */
extern char *func_02018b94(void);
extern void func_ov000_021b12a4(unsigned);
typedef struct { unsigned script; } ScriptHead;
static ScriptHead read_script_head(void) {
    ScriptHead head;
    __builtin_memcpy(&head,func_02018b94(),sizeof head);
    return head;
}
#define SysWork_GetStoryEvent() (&(ScriptHead){read_script_head().script})
#define Ov000_StartScript func_ov000_021b12a4
extern void *native_random_state(void);
typedef __typeof__(data_02102c64) NativeRandom;
#define data_02102c64 (*(NativeRandom *)native_random_state())
_Static_assert(sizeof(MenuLayout)==40,"EUR choice layouts");
#include "build/room-abi/ov012_room.c"
/* The shared menu uses a 20-byte DS button with a callback index.
 * Only the four scalar words cross the ABI. Never copy a native draw
 * pointer over the label or the next control. */
extern CellAnimation *choice_buttons[8];
#define ButtonAnimation StoryButtonAnimation
#define data_ov000_021c760c choice_buttons
#include "build/room-abi/back.inc"
#undef data_ov000_021c760c
#include "../src/overlay000/Ov000_DrawBackButton.c"
#undef ButtonAnimation
void update_menu_back(void *record) {
    Ov000Button button;
    _Static_assert(__builtin_offsetof(Ov000Button,draw)==16,"button words");
    __builtin_memcpy(&button,record,16);
    Ov000_SetButtonDraw(&button,Ov000_DrawBackButton);
    Ov000_UpdateButton(&button);
    Ov000_DrawButton(&button);
    __builtin_memcpy(record,&button,16);
}
#include "../src/overlay012/Ov012_FadeOut.c"
#include "../src/overlay012/Ov012_OnVBlank.c"
#include "../src/overlay012/gOv012_ButtonAnimations.c"
#include "../src/overlay012/gOv012_ButtonPositions.c"
#include "../src/overlay012/gOv012_ButtonSizes.c"
#include "../src/overlay012/gOv012_ButtonCallbacks.c"
#include "../src/overlay012/gOv012_MapPicturePaths.c"
#include "../src/overlay012/gOv012_OutlinePositions.c"
#include "../src/overlay012/gOv012_NextObjects.c"
#include "../src/overlay012/gOv012_ObjectMenus.c"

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
_Static_assert(__builtin_offsetof(SharedState,step)==0xb6c,"scene step");
#include "../src/overlay012/Ov012_RunRoomScene.c"
#include "../src/overlay012/Ov012_FinishRoom.c"
#include "../src/overlay012/gOv012_RoomSteps.c"
int room_internal_step(void) { return gOv012_Room.step; }
int room_internal_object(void) { return gOv012_Room.object; }
int room_step_available(int step) {
    /* The fifth entry is the original scene-complete sentinel. */
    _Static_assert(sizeof(gOv012_RoomSteps)/sizeof(*gOv012_RoomSteps)==5,"room steps");
    return (unsigned)step<4 ? gOv012_RoomSteps[step]!=0 :
           step==4 && !gOv012_RoomSteps[4];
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
static int check_mail_draw(void) {
    extern int host_obj_shown[2];
    extern unsigned char host_oam[2048];
    extern void func_02005ca0(int),func_02005e20(int);
    Ov000Button *b=gOv012_Room.buttons;
    Ov000_InitButton(b,gOv012_ButtonPositions[0][0],gOv012_ButtonPositions[0][1],
                     gOv012_ButtonSizes.sizes[0][0],gOv012_ButtonSizes.sizes[0][1]);
    Ov000_SetButtonDraw(b,gOv012_ButtonCallbacks[0]);
    int animation=setButtonAnimation(b,gOv012_ButtonAnimations);
    if (b->draw!=Ov012_DrawMailButton || b->frame!=FRAME_RUNNING) return 0;
    Ov000_SetButtonAnimation(b,animation,0);
    extern void func_02005ee0(void),host_touch(int,int,int);
    func_02005ee0();
    int y=0;
    for (int pressed=0;pressed<2;pressed++) {
        func_02005ca0(ENGINE_MAIN);
        host_touch(pressed,b->x+1,b->y+1);
        Ov000_UpdateButton(b);
        if (Ov012_GetPressedButton()!=(pressed ? b : 0)) return 0;
        Ov000_DrawButton(b);
        func_02005e20(ENGINE_MAIN);
        if (!host_obj_shown[0]) return 0;
        if (pressed && host_oam[0]!=y+1) return 0;
        y=host_oam[0];
    }
    host_touch(0,0,0);
    Ov000_UpdateButton(b);
    if (!b->chosen || Ov012_GetPressedButton()) return 0;
    setButtonAnimation(b,gOv012_ButtonAnimations);
    func_02005ca0(ENGINE_MAIN);
    Ov000_DrawButton(b);
    func_02005e20(ENGINE_MAIN);
    if (!host_obj_shown[0]) return 0;
    Ov000_ShowButton(b,0);
    Ov000_SetButtonActive(b,0);
    func_02005ca0(ENGINE_MAIN);
    Ov000_DrawButton(b);
    func_02005e20(ENGINE_MAIN);
    return !b->active && !host_obj_shown[0];
}

int check_room_banks(void) {
    Room *r=&gOv012_Room;
    REG_BLDCNT=0x3fff;
    REG_DB_BLDCNT=0x1fbf;
    Ov000_StopEffect(0);
    if (REG_BLDCNT!=0x3f3f || REG_DB_BLDCNT!=0x1fbf) return 0;
    Ov000_StopEffect(1);
    if (REG_DB_BLDCNT!=0x1f3f) return 0;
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
        if (!check_mail_draw()) return 0;
        check_free();
        for (int s=0;s<4;s++) {
            if (loaded[s][0] || loaded[s][1]) return 0;
            for (int i=0;i<counts[s];i++) if (sets[s][i]) return 0;
        }
    }
    return 1;
}


int check_room_shared(void) {
    if (gSharedState.result!=12 || gSharedState.choice!=5 || gKeys.pressed!=KEY_UP ||
        gSave.language!=3) return 0;
    gSharedState.music=71;
    gSharedState.lastMusic=90;
    gSharedState.choice=7;
    gKeys.pressed=KEY_DOWN;
    gSave.language=1;
    return 1;
}

int check_room_layer(int n) {
    Room *room=&gOv012_Room;
    extern int trigger_failed(void);
    room->view=VIEW_ROOM;
    if (n<3) {
        if (SysWork_GetPartOfDay()!=n) return 0;
        Ov012_LoadBackground(VIEW_ROOM);
    } else {
        room->highlight=File_Load(gOv012_HighlightPaths.paths[n-3],4,0);
        if (!room->highlight) return 0;
        Ov012_OnVBlank();
        if (room->highlight) return 0;
    }
    return !trigger_failed();
}
int check_room_hit(const unsigned char *expected) {
    gOv012_Room.view=VIEW_ROOM;
    Ov012_LoadHitMap();
    if (!gOv012_Room.hitMapTiles) return 0;
    for (int i=0;i<256*192;i++)
        if (Ov012_GetObjectAt(i%256,i/256)!=expected[i]) return 0;
    Ov012_FreeHitMap();
    return 1;
}

int check_room_start(void) {
    extern int trigger_failed(void);
    if (!Ov012_InitRoom()) return 0;
    gSharedState.result=OBJECT_DOOR;
    gSharedState.choice=0;
    gSave.language=3;
    if (!Ov012_StartRoom() || trigger_failed()) return 0;
    Ov012_OnVBlank();
    Room *r=&gOv012_Room;
    return !trigger_failed() && gSharedState.result==OBJECT_NONE &&
        gSharedState.music==MUSIC_ROOM && r->object==OBJECT_NONE &&
        r->hitMap && r->cameraPath && r->sprites[0] &&
        r->buttonList[0]==r->buttons && r->buttons[0].draw==Ov012_DrawMailButton;
}

int check_room_update(void) {
    extern int trigger_failed(void);
    Room *r=&gOv012_Room;
    unsigned before=r->mailSoundDelay;
    if (!before || Ov012_UpdateRoom() || trigger_failed()) return 0;
    Ov012_OnVBlank();
    return !trigger_failed() && r->mailSoundDelay==before-1;
}

int check_room_finish(void) {
    extern int trigger_failed(void);
    Room *r=&gOv012_Room;
    r->object=OBJECT_DOOR;
    gSharedState.step=3;
    if (Ov012_RunRoomScene() || trigger_failed() || gSharedState.step!=4 ||
        gSharedState.result!=OBJECT_DOOR || !room_step_available(4) ||
        room_step_available(-1) || room_step_available(5)) return 0;
    return Ov012_RunRoomScene()==1;
}
