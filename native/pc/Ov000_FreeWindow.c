/* Frees the pictures of the window, and the texts of a menu that was not drawn. */
#include "game/ov000_story.h"

void Ov000_FreeWindow(void) {
    void *frameFile = gOv000_Story.window.frameFile;
    StoryWindow *window = &data_ov000_021c75c4;

    if (window->iconAnimations)
        SpriteSet_Free(window->iconAnimations, window->icons, window->iconsLoaded);
    if (window->cursorAnimations)
        SpriteSet_Free(window->cursorAnimations, window->cursors, window->cursorsLoaded);
    if (window->buttonAnimations)
        SpriteSet_Free(window->buttonAnimations, window->buttons, window->buttonsLoaded);
    window->iconAnimations = window->cursorAnimations = window->buttonAnimations = 0;
    window->iconCells = window->cursorCells = window->buttonCells = 0;
    window->spritesLoaded = 0;
    if (frameFile != 0) {
        Task_InvokeLocked(window->frameFile);
    }
    if (window->barFile != 0) {
        Task_InvokeLocked(window->barFile);
    }
    if (window->heading != 0) {
        Task_InvokeLocked(window->heading);
    }
    if (window->choices != 0) {
        Task_InvokeLocked(window->choices);
    }
    window->frameFile = window->barFile = 0;
    window->heading = window->choices = 0;
    window->barColoursWaiting = window->frameColoursWaiting = 0;
}
