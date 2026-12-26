#include "controls.h"
unsigned char gKeys[0x94];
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
