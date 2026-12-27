#include "game/ov021_core.h"

#include "geometry_buffer.h"

extern void Object3d_Draw(void);        /* draws the 3D objects */
extern int gDepthBufferW, gManualSort;        /* see Ov021_InitScreens */

int Ov021_DrawScripts(void) {
    ScriptPlayer_Draw();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Draw();
        G3_SwapBuffers(gManualSort, gDepthBufferW);
    }
    return 1;
}
