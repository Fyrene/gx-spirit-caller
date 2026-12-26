#include "game/ov000_story.h"
#include <stdlib.h>
#include <stdio.h>

Script gOv000_Script;
Portrait gOv000_Portraits[PORTRAITS];
extern int Ov000_CmdGetFlag(int *), Ov000_CmdSetFlag(int *), Ov000_CmdSetNextMode(int *);
extern int Ov000_CmdBustupMove(int *), Ov000_CmdWaitMove(int *);

/* EUR command indices and arities. No emulated addresses or generic
 * successful fallback for commands still missing from the port. */
CommandName gOv000_CommandNames[COMMANDS] = {
    [5] = {"BustupMove", 4}, [6] = {"WaitMove", 1},
    [38] = {"SetFlag", 2}, [39] = {"GetFlag", 1}, [45] = {"SetNextMode", 1}
};
StoryCommand pc_story_command(int index) {
    static const StoryCommand calls[COMMANDS] = {
        [5] = Ov000_CmdBustupMove, [6] = Ov000_CmdWaitMove,
        [38] = Ov000_CmdSetFlag, [39] = Ov000_CmdGetFlag, [45] = Ov000_CmdSetNextMode
    };
    if ((unsigned)index >= COMMANDS || !calls[index]) {
        fprintf(stderr, "Unported story command %d\n", index);
        abort();
    }
    return calls[index];
}

Story gOv000_Story;
Screens gOv000_Screens;
