#include "game/ov012_core.h"

/* EUR overlay 12 path tables. Only names live here. File_Load owns
 * the actual assets from the player's cartridge. */
char gOv012_PathEmpty[] = "";
char gOv012_PathMapGake[] = "map/N_Gake.LZ5bg";
char gOv012_PathMapMori2[] = "map/N_Mori2.LZ5bg";
char gOv012_PathMapMichi[] = "map/N_Michi.LZ5bg";
char gOv012_PathMapMori1[] = "map/N_Mori1.LZ5bg";
char gOv012_PathMapMinato[] = "map/N_Minato.LZ5bg";
char gOv012_PathMapKaigan1[] = "map/N_Kaigan1.LZ5bg";
char gOv012_PathMapKaigan2[] = "map/N_Kaigan2.LZ5bg";
char gOv012_PathPersonNanr[] = "map/HitoObj.LZNANR";
char gOv012_PathPersonNclr[] = "map/HitoObj.LZNCLR";
char gOv012_PathPersonNcgr[] = "map/HitoObj.LZNCGR";
char gOv012_PathPersonNcer[] = "map/HitoObj.LZNCER";
char gOv012_PathRoomNcer[] = "MyRoom/Room_Obj.LZNCER";
char gOv012_PathRoomNanr[] = "MyRoom/Room_Obj.LZNANR";
char gOv012_PathRoomNcgr[] = "MyRoom/Room_Obj.LZNCGR";
char gOv012_PathRoomNclr[] = "MyRoom/Room_Obj.LZNCLR";
char gOv012_PathSatelliteNsbca[] = "TEST/Satellite.LZnsbca";
char gOv012_PathSatelliteNsbma[] = "TEST/Satellite.LZnsbma";
char gOv012_PathSatelliteNsbmd[] = "TEST/Satellite.LZnsbmd";
char gOv012_PathMapButtonNcer[] = "map/SitaMapButton.LZNCER";
char gOv012_PathMapButtonNanr[] = "map/SitaMapButton.LZNANR";
char gOv012_PathMapButtonNcgr[] = "map/SitaMapButton.LZNCGR";
char gOv012_PathMapButtonNclr[] = "map/SitaMapButton.LZNCLR";
char gOv012_PathNoGoOut[] = "BSC/SYSMSG_NO_GO_OUT.bysc";
char gOv012_PathSave[] = "BSC/SYSMSG_SAVE.bysc";
char gOv012_PathSleep[] = "BSC/SYSMSG_SLEEP.bysc";
char gOv012_PathNoSleepFormat[] = "BSC/SYSMSG_NOSLEEP_%d.bysc";
char gOv012_PathNoSleepYet[] = "BSC/SYSMSG_NOSLEEP_YET.bysc";

SpriteFiles gOv012_WeekdayFiles = {
    "map/Youbi_#.LZNCER", "map/Youbi_#.LZNANR", "map/Youbi_#.LZNCGR", "map/Youbi_#.LZNCLR"
};
static const char hit[] = "map/Nisi_Atari.LZ5bg";
static const char background[] = "MyRoom/b_bg16_a_u.LZ5bg";
RoomPaths gOv012_HitMapPaths = {{"/MyRoom/RoomAtari.LZ5bg", hit, hit, hit, hit, hit}};
RoomPaths gOv012_HighlightPaths = {{
    "MyRoom/High_Door.LZ5bg", "MyRoom/High_Disk.LZ5bg", "MyRoom/High_Chest.LZ5bg",
    "MyRoom/High_Bed.LZ5bg", "MyRoom/High_Pda.LZ5bg", "MyRoom/High_Pc.LZ5bg"
}};
RoomPaths gOv012_BackgroundPaths = {{
    "MyRoom/b_bg16_u_%x.LZ5bg", background, background, background, background, background
}};
