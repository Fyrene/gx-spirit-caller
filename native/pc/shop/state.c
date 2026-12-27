#include "game/ov008_core.h"

_Static_assert(sizeof(Pack) == 52, "pack inventory stride");
/* EUR 021b2eac is the object itself, not another pointer slot. */
PackInfo *gOv008_InfoPointer = &gOv008_Info;
const SpriteFiles gOv008_ButtonFiles = {
    "Getpack/pack_bottan.LZNCER", "Getpack/pack_bottan.LZNANR",
    "Getpack/pack_bottan.LZNCGR", "Getpack/pack_bottan.LZNCLR"};
const SpriteFiles gOv008_RarityFiles = {
    "Getpack/rare.LZNCER", "Getpack/rare.LZNANR",
    "Getpack/rare.LZNCGR", "Getpack/rare.LZNCLR"};
char gOv008_PathBgUe[] = "/Getpack/bg_ue.LZ5bg";
char gOv008_PathBgFrameOutExt[] = "/Getpack/bg_frame_out_ext.LZ5bg";
char gOv008_PathBgFrameOutAlt[] = "/Getpack/bg_frame_out_alt.LZ5bg";
char gOv008_PathBgBackground[] = "/Getpack/bg_background.LZ5bg";
char gOv008_PathPack01[] = "/Pack/pack01.5bg";
char gOv008_PathObjStockNumeric[] = "/Getpack/obj_stock_numeric.LZ5bg";
char gOv008_PathObjNumUe[] = "/Getpack/obj_num_ue.LZ5bg";
char gOv008_PathObjStockCursor[] = "/Getpack/obj_stock_cursor.LZ5bg";
char gOv008_PathObjSpackCursor[] = "/Getpack/obj_spack_cursor.LZ5bg";
char gOv008_PathObjScardCursor[] = "/Getpack/obj_scard_cursor.LZ5bg";
char gOv008_PathObjNumDp[] = "/Getpack/obj_num_dp.LZ5bg";
char gOv008_PathTanka[] = "/Getpack/tanka.5pl";
char gOv008_PathPackJapanese[] = "/Pack/pack%02d.5bg";
char data_ov008_021b2680[] = "/Pack/pack%02d_e.5bg";
char gOv008_PathNoCard[] = "/card128/0000.5tx";
char gOv008_PathSmallPackJapanese[] = "/Pack/s_pack%02d.5bg";
char gOv008_PathObjAnime[] = "/Getpack/obj_anime.LZ5bg";
char gOv008_CompleteSign[] = "!";
char gOv008_PathPackTextureJapanese[] = "/Pack/pack%02d.5tx";
char gOv008_PathPackTexture[] = "/Pack/pack%02d_e.5tx";
char gOv008_PathPageLr[] = "/Duel2D/page_lr.LZ5bg";
