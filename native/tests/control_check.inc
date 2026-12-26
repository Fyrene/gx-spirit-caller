#include "controls.h"
extern unsigned char gKeys[0x94];
static void check_control_sample(void)
{
    int x,y;
    Touch_Init();
    pc_sample_controls(1,1,97,151);
    CHECK(Touch_IsHeldRaw() && Touch_IsHeld() && Touch_IsPressed());
    CHECK(!Touch_IsPressedTwice() && !Touch_IsReleased());
    Touch_GetStartPoint(&x,&y);
    CHECK(x==97 && y==151);
    PcKeys keys;
    memcpy(&keys,gKeys+0x50,sizeof keys);
    CHECK(keys.current==1 && keys.pressed==1);
    int read_scene_buttons(void);
    CHECK(read_scene_buttons()==1);
    Keys_Update();
    Touch_Update();
    memcpy(&keys,gKeys+0x50,sizeof keys);
    CHECK(keys.current==1 && !keys.pressed && !Touch_IsPressed() && Touch_IsHeld());
    pc_sample_controls(0,0,0,0);
    CHECK(Touch_IsReleased() && !Touch_IsHeldRaw());
    Touch_GetReleasePoint(&x,&y);
    CHECK(x==97 && y==151);
    pc_sample_controls(0,1,122,51);
    Touch_GetPoint(&x,&y);
    CHECK(x==122 && y==51 && Touch_IsPressedTwice());
    Touch_Init();
    CHECK(!Touch_IsHeld() && !Touch_IsPressedTwice());
}

static void check_video_layers(void)
{
    extern void *func_0201d4b4(int), *func_0201d530(int);
    extern unsigned char host_obj_tiles[2][0x40000];
    CHECK(!func_0201d4b4(4) && !func_0201d4b4(9) && !func_0201d530(10));
    for (int layer=0;layer<4;layer++) {
        CHECK(func_0201d4b4(layer) && func_0201d4b4(layer+5));
        CHECK(func_0201d4b4(layer)!=func_0201d4b4(layer+5));
        CHECK(func_0201d530(layer)!=func_0201d530(layer+5));
    }
    CHECK(func_0201d530(4)==host_obj_tiles[0]);
    CHECK(func_0201d530(9)==host_obj_tiles[1]);
}
