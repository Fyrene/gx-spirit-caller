"""Compile portable portions of the mixed DS title translation unit unchanged."""
from pathlib import Path

source = Path("../src/overlay018/ov018_title.c").read_text()


def section(first, end):
    start = source.index(first)
    return source[start:source.index(end, start)]


source = Path("../src/overlay014/ov014_menu.c").read_text()
press = section("int Ov014_PressMenuButton", "/* Draws \"Hair\"")
source = Path("../src/overlay014/Ov014_FinishMenu.c").read_text()
Path("build/buttons.inc").write_text(
    press + section("#define TITLE_AMATEUR", "/* Frees")
    + "static void store_player(CharaMakeMenu *menu) {\n"
    + section("    if (menu->toKeyboard", "    return 1;") + "}\n"
)

source = Path("../src/overlay012/func_ov012_021c9da0.c").read_text()
room = section("int func_ov012_021ca36c", "void func_ov012_021ca814(int mode) {")
room += section("Ov012Button *func_ov012_021caf44(void) {","int func_ov012_021caf80")
room += section("void func_ov012_021cb088(void) {","void func_ov012_021cb320")
room = room.replace("*(volatile unsigned short *)0x04000008","REG_BG0CNT")
room = room.replace("(nav.map - 1)[p->selection]","nav.map[p->selection - 1]")
room = room.replace("(choices.entry - 1)[state->selection]","choices.entry[state->selection - 1]")
room = room.replace("data_02104bac.keys","data_02104bac.pressed")
room = room.replace("func_02006c0c","host_file")
room = room.replace("Sprite sprite;", "BackgroundLoad sprite;")
for old,new in zip("picture kind x y z enabled a b mode u v w h flag16".split(),
                   "file layer map tileOffset paletteOffset useExtendedPalette x y extendedSlot left top right bottom useArea".split()):
    room=room.replace("sprite."+old+" ","sprite."+new+" ")
room=room.replace("Task_Invoke(sprite.picture)","Task_Invoke(sprite.file)")
Path("build/room.inc").write_text(room)
