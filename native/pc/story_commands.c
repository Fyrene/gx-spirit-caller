#include "game/ov000_story.h"
#include <stdlib.h>
#include <stdio.h>

Script gOv000_Script;
Portrait gOv000_Portraits[PORTRAITS];
extern int Ov000_CmdGetFlag(int *), Ov000_CmdSetFlag(int *), Ov000_CmdSetNextMode(int *);
extern int Ov000_CmdBustupMove(int *), Ov000_CmdWaitMove(int *);
extern int Ov000_CmdDrawText(int *), Ov000_CmdBustupSet(int *), Ov000_CmdBustupExp(int *);
extern int Ov000_CmdName(int *), Ov000_CmdNameIdx(int *), Ov000_CmdSelect(int *);
extern int Ov000_CmdWaitText(void), Ov000_CmdWaitSelect(void), Ov000_CmdGetSelResult(void);
extern int Ov000_CmdSaveGame(void), Ov000_CmdGetWriteError(void);
extern int Ov000_CmdSetFold(int *);

static int wait_text(int *args) { (void)args; return Ov000_CmdWaitText(); }
static int wait_select(int *args) { (void)args; return Ov000_CmdWaitSelect(); }
static int selection(int *args) { (void)args; return Ov000_CmdGetSelResult(); }
static int save_game(int *args) { (void)args; return Ov000_CmdSaveGame(); }
static int save_status(int *args) { (void)args; return Ov000_CmdGetWriteError(); }

extern int Ov000_CmdWindow(int *), Ov000_CmdWinWait(void);
extern int Ov000_CmdPlaySE(int *), Ov000_CmdStopSE(int *);
extern int Ov000_CmdPlayBGM(int *), Ov000_CmdStopBGM(void);
static int stop_music(int *args) { (void)args; return Ov000_CmdStopBGM(); }
extern int Ov000_CmdSetBgImm(int *), Ov000_CmdWipe(int *), Ov000_CmdSetBright(int *);
extern int Ov000_CmdWaitWipe(void), Ov000_CmdSetBrightWait(void), Ov000_CmdStopMapBGM(void);
extern int Ov000_CmdSetBlackRoom(int *);
static int wait_wipe(int *args) { (void)args; return Ov000_CmdWaitWipe(); }
static int wait_bright(int *args) { (void)args; return Ov000_CmdSetBrightWait(); }
static int stop_map_music(int *args) { (void)args; return Ov000_CmdStopMapBGM(); }
extern int Ov000_CmdMoveToStructure(int *), Ov000_CmdWaitMoveToStructure(void);
extern int Ov000_CmdStopMapWin(int *);
static int wait_window(int *args) { (void)args; return Ov000_CmdWinWait(); }
static int wait_arrival(int *args) { (void)args; return Ov000_CmdWaitMoveToStructure(); }

extern int Ov000_CmdSetTimeMin(int *), Ov000_CmdSetDuelType(int *);
extern int Ov000_CmdWaitBg(void), Ov000_CmdInitTarget(void);
static int wait_bg(int *args) { (void)args; return Ov000_CmdWaitBg(); }
static int init_target(int *args) { (void)args; return Ov000_CmdInitTarget(); }

extern int Ov000_CmdAddTime(int *), Ov000_CmdWaitTime(int *), Ov000_CmdWinWave(int *);
extern int Ov000_CmdGotoNextDay(void);
static int next_day(int *args) { (void)args; return Ov000_CmdGotoNextDay(); }
extern int Ov000_CmdMapWarp(int *), Ov000_CmdGetFirstSpirit(void);
extern int Ov000_CmdSetBgNow(void), Ov000_CmdRetBg(void), Ov000_CmdSetBgRoomBtm(void);
extern int Ov000_CmdPlayLastBGM(void);
static int first_spirit(int *args) { (void)args; return Ov000_CmdGetFirstSpirit(); }
static int current_bg(int *args) { (void)args; return Ov000_CmdSetBgNow(); }
static int restore_bg(int *args) { (void)args; return Ov000_CmdRetBg(); }
static int room_bottom(int *args) { (void)args; return Ov000_CmdSetBgRoomBtm(); }
static int last_music(int *args) { (void)args; return Ov000_CmdPlayLastBGM(); }

/* EUR 021b5798. One row per duel location, columns by part of day. */
u8 gOv000_DuelPlaces[][3] = {
    {0,1,2}, {3,4,5}, {6,7,8}, {9,10,11}, {12,13,14}, {15,16,17},
    {18,18,18}, {19,20,21}, {22,23,24}, {25,26,27}, {28,29,30},
    {31,32,33}, {34,35,36}, {37,38,39}, {40,41,42}, {43,43,43},
    {44,44,44}, {45,45,45}, {46,46,46}, {47,47,47}, {48,48,48},
    {50,51,52}, {53,53,53}, {55,56,57}, {58,58,58}, {59,59,59},
    {60,60,60}, {61,61,61}, {62,62,62}, {63,63,63}, {64,64,64}
};

/* EUR command indices and arities. No emulated addresses or generic
 * successful fallback for commands still missing from the port. */
CommandName gOv000_CommandNames[COMMANDS] = {
    [1] = {"DrawText", 2}, [2] = {"WaitText", 0},
    [3] = {"BustupSet", 2}, [4] = {"BustupExp", 2},
    [5] = {"BustupMove", 4}, [6] = {"WaitMove", 1},
    [7] = {"Name", 2}, [8] = {"NameIdx", 2}, [9] = {"Select", 3},
    [10] = {"WaitSelect", 0}, [11] = {"GetSelResult", 0},
    [13] = {"SetTimeMin", 1}, [20] = {"SetDuelType", 4},
    [25] = {"WaitBg", 0}, [50] = {"InitTarget", 0},
    [12] = {"AddTime", 1}, [23] = {"SetBgNow", 0}, [24] = {"SetBgRoomBtm", 0},
    [14] = {"GotoNextDay", 0},
    [27] = {"RetBg", 0}, [36] = {"PlayLastBGM", 0},
    [46] = {"WaitTime", 1}, [47] = {"WinWave", 2},
    [51] = {"MapWarp", 3}, [52] = {"GetFirstSpirit", 0},
    [16] = {"SaveGame", 0}, [17] = {"SetFold", 1}, [18] = {"GetWriteError", 0},
    [30] = {"Window", 1}, [31] = {"WinWait", 0}, [34] = {"PlaySE", 1}, [35] = {"StopSE", 1},
    [32] = {"PlayBGM", 1}, [33] = {"StopBGM", 0},
    [21] = {"SetBg", 3}, [22] = {"SetBgImm", 3},
    [28] = {"Wipe", 2}, [29] = {"WaitWipe", 0},
    [40] = {"SetBright", 3}, [42] = {"SetBrightWait", 0},
    [48] = {"StopMapBGM", 0}, [49] = {"SetBlackRoom", 1},
    [43] = {"MoveToStructure", 1}, [44] = {"WaitMoveToStructure", 0}, [53] = {"StopMapWin", 1},
    [38] = {"SetFlag", 2}, [39] = {"GetFlag", 1}, [45] = {"SetNextMode", 1}
};
StoryCommand pc_story_command(int index) {
    static const StoryCommand calls[COMMANDS] = {
        [1] = Ov000_CmdDrawText, [2] = wait_text,
        [3] = Ov000_CmdBustupSet, [4] = Ov000_CmdBustupExp,
        [5] = Ov000_CmdBustupMove, [6] = Ov000_CmdWaitMove,
        [7] = Ov000_CmdName, [8] = Ov000_CmdNameIdx, [9] = Ov000_CmdSelect,
        [10] = wait_select, [11] = selection,
        [13] = Ov000_CmdSetTimeMin, [20] = Ov000_CmdSetDuelType,
        [25] = wait_bg, [50] = init_target,
        [12] = Ov000_CmdAddTime, [23] = current_bg, [24] = room_bottom,
        [14] = next_day,
        [27] = restore_bg, [36] = last_music,
        [46] = Ov000_CmdWaitTime, [47] = Ov000_CmdWinWave,
        [51] = Ov000_CmdMapWarp, [52] = first_spirit,
        [16] = save_game, [17] = Ov000_CmdSetFold, [18] = save_status,
        [30] = Ov000_CmdWindow, [31] = wait_window, [34] = Ov000_CmdPlaySE, [35] = Ov000_CmdStopSE,
        [32] = Ov000_CmdPlayBGM, [33] = stop_music,
        [21] = Ov000_CmdSetBg, [22] = Ov000_CmdSetBgImm,
        [28] = Ov000_CmdWipe, [29] = wait_wipe,
        [40] = Ov000_CmdSetBright, [42] = wait_bright,
        [48] = stop_map_music, [49] = Ov000_CmdSetBlackRoom,
        [43] = Ov000_CmdMoveToStructure, [44] = wait_arrival, [53] = Ov000_CmdStopMapWin,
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
