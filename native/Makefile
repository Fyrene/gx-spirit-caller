.DEFAULT_GOAL := windows
include duel_common.mk
include creation.mk
OV = ../src/overlay018
SRC = $(addprefix ../src/main/func_02005,d54.c dac.c ca0.c e20.c) $(CARD_TABLES) video_memory.c oam.c dispatch.c ../src/main/func_02000e70.c ../src/main/func_02000ec8.c ../src/main/func_02000c44.c ../src/main/SysWork_ClearField0x810.c main.c scene.c host2d.c host_text.c build/ov018_title.c $(addprefix ../src/main/func_0200,1bc8.c 1d0c.c 1d68.c 1c98.c 1ef4.c 1e40.c) ../src/main/func_020a991c.c $(OV)/Ov018_RunTitleScene.c \
      $(OV)/gOv018_TitleSteps.c $(wildcard $(OV)/*Widths.c $(OV)/Ov018_*Colours.c $(OV)/*555*.c)
TRIGGER_UNITS = ov011_021d0938 ov011_021d0ffc 02000fc8 020186c8 0201c6a0 0201c1bc ov000_021b3004 ov011_021cffe4 ov011_021cf640 ov011_021ca630
TRIGGER_UNITS += $(addprefix ov011_021,d1b70 d1ce8 d1d18 d1d30 cf060 ceffc cfb70 cfbcc)
TRIGGER_GEN = $(addprefix build/,$(addsuffix .c,$(TRIGGER_UNITS)))
$(TRIGGER_GEN): $(addprefix ../src/overlay011/func_ov011_021,d1b70.c d1ce8.c d1d30.c cf060.c ceffc.c cfb70.c cfbcc.c) ../src/overlay011/ov011_021d1d18.c
$(TRIGGER_GEN) &: trigger_build.py ../src/main/func_02000fc8.c $(addprefix ../src/overlay011/func_ov011_021d,0938.c 0ffc.c) $(addprefix ../src/main/func_,020186c8.c 0201c6a0.c 0201c1bc.c) ../src/overlay000/func_ov000_021b3004.c $(addprefix ../src/overlay011/func_ov011_021c,ffe4.c f640.c a630.c)
	mkdir -p build
	python3 -B trigger_build.py
TRIGGER = ../src/overlay000/ov000_021ac760.c ../src/overlay000/ov000_021ae4ac.c ../src/overlay011/ov011_021d091c.c $(addprefix ../src/main/func_020,0127c.c 18e88.c 19160.c) trigger.c $(TRIGGER_GEN) ../src/main/data_020b59a0.c $(addprefix ../src/main/func_0201,3a50.c 3aa0.c 8b94.c 8b48.c b75c.c b7fc.c be98.c bf04.c bf4c.c c198.c bea8.c bddc.c b7e0.c 8a2c.c 969c.c 967c.c 9664.c 3a64.c 8fbc.c 8fa0.c 8ecc.c 9210.c)
TRIGGER += $(addprefix ../src/overlay011/ov011_021c,a6ac.c f048.c db94.c) ../src/overlay011/func_ov011_021ce4d4.c $(addprefix ../src/overlay011/data_ov011_021d,3594.c 35ac.c) $(addprefix ../src/overlay000/func_ov000_021b,1d10.c 1d24.c)
TRIGGER += $(addprefix ../src/overlay011/func_ov011_021c,9d60.c 9d80.c f2b8.c ff9c.c a600.c) $(addprefix ../src/overlay011/ov011_021c,a664.c a67c.c f2dc.c bc08.c)
TRIGGER += $(addprefix ../src/overlay000/ov000_021a,ce4c.c ce6c.c ce84.c ed18.c dc30.c) ../src/overlay000/func_ov000_021b2f98.c
VM_PARTS = 1268 12a4 13e4 13f4 1414 142c 1888 18c8 1910 2104 215c 23b0 284c 28d4
VM_SRC = $(addprefix build/vm_,$(addsuffix .c,$(VM_PARTS)))
$(VM_SRC) build/vm_1444.inc &: vm_build.py $(addprefix ../src/overlay000/func_ov000_021b,$(addsuffix .c,$(VM_PARTS) 1444))
	mkdir -p build
	python3 -B vm_build.py
TRIGGER += $(VM_SRC) ../src/overlay000/func_ov000_021b06fc.c ../src/overlay000/ov000_021ae474.c ../src/main/func_02013998.c $(addprefix ../src/overlay000/func_ov000_021b,296c.c 2984.c 2a00.c 1c08.c 1cfc.c 11f4.c) $(addprefix ../src/main/func_0201,8b34.c 9494.c 9528.c)
MAP = build/map_view.c ../src/overlay011/func_ov011_021ccf8c.c $(TRIGGER) map.c build/resource_blocks.c ../src/overlay011/func_ov011_021d0afc.c ../src/overlay011/data_ov011_021d300c.c $(OBJ_SHIFT) $(addprefix ../src/overlay000/func_ov000_021a,ae54.c f4bc.c b4bc.c b520.c b5ac.c)
MAP += $(addprefix ../src/overlay011/data_ov011_021d,2fb4.c 2fe4.c 2ff8.c) ../src/overlay000/ov000_021ac530.c ../src/overlay000/func_ov000_021ac478.c ../src/overlay000/func_ov000_021ac508.c
build/window.inc build/window_input.c &: window_build.py $(addprefix ../src/overlay000/func_ov000_021a,ed8c.c e218.c)
	mkdir -p build
	python3 -B window_build.py
EVENT = window.c build/window_input.c $(addprefix ../src/main/func_0200,1dc4.c 1e5c.c 1e84.c 55b4.c) $(addprefix ../src/overlay000/ov000_021a,d464.c d484.c ecd8.c f3b8.c) $(addprefix ../src/overlay000/func_ov000_021a,f378.c f3f0.c) ../src/overlay000/func_ov000_021b20ec.c script_vm.c $(addprefix ../src/overlay000/func_ov000_021b,1ab4.c 2324.c 2350.c 2384.c 244c.c 24a8.c 26d8.c)
CARD = io_clock.c ../src/main/func_02019184.c lz.c $(addprefix ../src/main/func_0202,b12c.c c070.c c0c0.c c1ac.c) $(addprefix ../src/main/data/data_020c,6af4.c 6b08.c) card.c deck.c $(addprefix ../src/main/func_020,06b10.c 38ad4.c) $(addprefix ../src/overlay000/func_ov000_021b,31f4.c 3230.c 32f4.c)
BG_UNITS = 021af47c 021af5e0 021afd10 021af4d8 021af560
BG_GEN = $(addprefix build/,$(addsuffix .c,$(BG_UNITS))) build/0201a3ec.c build/0201d4b4.c
$(BG_GEN) build/mask.inc &: background_build.py ../src/main/func_0201d4b4.c ../src/main/func_0201a3ec.c ../src/overlay011/func_ov011_021ca400.c $(addprefix ../src/overlay000/func_ov000_,$(addsuffix .c,$(BG_UNITS)))
	mkdir -p build
	python3 -B background_build.py
build/native build/checked-native build/gx.exe build/trigger-test: ../src/main/func_02005f2c.c
CORE = $(addprefix ../src/overlay000/func_ov000_021,ab62c.c af5c0.c b27f8.c b2820.c b1bb0.c) runtime_abi.c obj_resource.c $(TOUCH) $(BG_GEN) $(addprefix ../src/main/func_0201,9088.c 90c0.c a3b8.c a454.c a498.c b6c4.c b6e4.c) ../src/overlay011/data_ov011_021d3188.c ../src/overlay011/ov011_021cacec.c $(addprefix ../src/overlay000/func_ov000_021,afce8.c b0b04.c b0b38.c) overlay.c overlay_pending.c ../src/main/func_020071a4.c $(CARD) $(EVENT) ../src/main/func_0201942c.c $(addprefix ../src/overlay000/func_ov000_021ac,85c.c dcc.c 890.c) ../src/overlay000/ov000_021acae0.c ../src/overlay000/ov000_021acdc0.c ../src/main/data_020b4680.c event.c $(addprefix ../src/overlay000/func_ov000_021ab,4ec.c 564.c 5d8.c 688.c 6cc.c) $(addprefix ../src/main/func_0201,39b4.c 397c.c 9124.c) $(MAP) $(TITLE) native.c newgame.c ../src/main/func_02018be8.c ../src/main/func_0201aabc.c $(SAVE)
TITLE := $(SRC)
CH = ../src/overlay014
SRC += room_input.c ../src/overlay000/ov000_021ac7a8.c $(addprefix ../src/overlay000/func_ov000_021a,b4bc.c b4ec.c f4d8.c) $(addprefix ../src/main/func_0201,39b4.c 397c.c 9124.c)
SRC += island.c ../src/main/func_02018ecc.c ../src/main/func_02019160.c ../src/main/func_02019210.c bysc.c route.c room.c ../src/overlay012/data_ov012_021cc108.c ../src/overlay013/Ov013_GetPlacePicture.c story.c character.c newgame.c $(CH)/Ov014_GetLooks.c $(CH)/Ov014_RunCharaMakeScene.c $(CH)/gOv014_CharaMakeSteps.c ../src/main/func_02018be8.c ../src/main/func_0201aabc.c ../src/main/func_02011b9c.c
DUEL = ../src/overlay002/func_ov002_0
SRC += engine.c duel.c $(addprefix $(DUEL),21ae7b8.c 21b02f0.c 21bbf50.c 21d479c.c 21d0f48.c 21d1250.c 21ba834.c 21b91d0.c 21b91c4.c 21b91f8.c 21c37f4.c 229cd5c.c)
SRC += build/duel_storage.S $(SAVE)
SAVE = scene_state.c save_state.c $(addprefix ../src/main/func_020,08548.c 08598.c 19034.c 07e8c.c) ../src/main/data/data_020c3f8c.c ../src/main/data/data_020c3f90.c
FLAGS = -std=c11 -O2 -Wall -Wextra -fno-strict-aliasing -I. -I../include
ZIG ?= build/tool/ziglang/zig
# Exclude only DS heap and interrupt bootstrap. Keep both loader functions.
build/overlay.inc: ../src/main/func_02006950.c
	mkdir -p build
	sed '/^void func_02006950(void)/,/^}/d' $< >$@
CORE_DEPS = build/font_load.inc ../src/main/func_0201e4cc.c ../src/main/func_0201ef3c.c ../libs/nitro/func_0208e2f4.legacy.c card_context.h duel_common.mk nnsys/g2d.h nitro/g2.h nitro/gx.h nitro/gx_load.h build/mask.inc build/vm_1444.inc build/overlay.inc ../src/main/func_020071c4.c nitro/os_irq.h build/read_card.inc nitro/os_cache.h card.h nitro/fs.h nitro/types.h nitro/os_format.h ../src/main/func_02011b9c.c build/window.inc ../src/overlay000/func_ov000_021b1444.c portrait.h build/portraits.inc build/outline.inc build/event.inc build/mono.inc build/printer.inc build/dispatch.inc build/save.inc host2d.h build/scene2d.h build/shared.h build/font.inc build/text.inc game/newgame.h game/ov014_core.h nitro/mi.h game/ov018_core.h platform.h Makefile $(CORE) build/map.inc build/map_sprites.inc build/area.inc
DEPS = ../libs/nitro/func_0208e2f4.legacy.c card_context.h duel_common.mk nnsys/g2d.h nitro/g2.h nitro/gx.h nitro/gx_load.h build/dispatch.inc build/save.inc host2d.h build/scene2d.h build/shared.h build/font.inc build/text.inc island.h bysc.h build/bysc.inc queue.inc build/engine.inc duel.h room.h game/ov013_core.h build/room.inc story.h game/newgame.h game/ov014_core.h nitro/mi.h build/buttons.inc $(SRC) game/ov018_core.h platform.h  Makefile
.PHONY: windows test resources
windows: build/gx.exe
resources:
	python3 prepare.py "$(ROM)"
build/room.inc build/buttons.inc  &: ../src/overlay012/func_ov012_021c9da0.c $(CH)/ov014_menu.c $(CH)/Ov014_FinishMenu.c extract.py $(OV)/ov018_title.c
	mkdir -p build
	python3 extract.py
build/gx.exe: $(CORE_DEPS)
	$(ZIG) cc -target x86_64-windows-gnu $(CM_FLAGS) $(CORE) $(CM_SRC) $(PLAY_CHOICE) -lwinmm -lgdi32 -luser32 -o $@
build/native: $(CORE_DEPS)
	$(CC) $(CM_FLAGS) -fPIE -pie $(CORE) $(CM_SRC) $(PLAY_CHOICE) -o $@
build/gx-prototype.exe build/test build/checked: FLAGS += -DGX_PROTOTYPE
build/gx-prototype.exe: $(DEPS)
	$(ZIG) cc -target x86_64-windows-gnu $(FLAGS) $(SRC) -lwinmm -lgdi32 -luser32 -o $@
build/test: $(DEPS)
	$(CC) $(FLAGS) -fPIE -pie $(SRC) -o $@
test: build/test
	python3 check_title.py
	cd build && ./test --scripts && ./test --room && ./test --island && ./test --warning && ./test --confirm && ./test --keys && ./test --touch && ./test --new-game && ./test --alternate && ./test --resume-test && ./test --duel-test && ./test --visit && ./test --visit-alt && ./test --class && ./test --class-alt && ./test --guided && ./test --guided-save
build/engine.inc: duel_build.py $(addprefix $(DUEL),21b009c.c 21b00d0.c 21ba230.c 21ba38c.c 21c3754.c 21ba4ec.c 21ae89c.c 21b0b54.c 21d109c.c 21d05a4.c 21d4f18.c 21b025c.c 21b0388.c 21b04c8.c)
	mkdir -p build
	python3 duel_build.py

.PHONY: bundle
bundle: windows
	mkdir -p build/win64
	cp build/gx.exe build/choice.bin build/keyboard.bin build/creation.bin build/banks.bin build/sfx.bin build/card.bin build/event.bin build/map.bin build/title.bin build/character.bin build/opening.wav README.md build/win64/
.PHONY: prototype
prototype: build/gx-prototype.exe
	mkdir -p build/prototype
	cp build/gx-prototype.exe build/title.bin build/character.bin build/story.bin build/room.bin build/duel.bin build/island.bin build/opening.wav README.md build/prototype/

build/bysc.inc: bysc.py ../src/overlay000/func_ov000_021b1444.c
	mkdir -p build
	python3 bysc.py

.PHONY: checked
build/checked: $(DEPS)
	$(ZIG) cc $(FLAGS) -fPIE -pie -O1 -fsanitize=undefined -fno-sanitize-recover=all $(SRC) -o $@
checked: build/checked
	cd build && ./checked --scripts && ./checked --room && ./checked --keys && ./checked --warning && ./checked --confirm && ./checked --guided-save

build/ov018_title.c build/scene2d.h build/shared.h build/font.inc build/text.inc &: host_scene.py $(OV)/ov018_title.c ../include/game/scene2d.h ../include/game/ov018_core.h $(addprefix ../src/main/func_0200,1f18.c 2538.c 3f70.c 4f58.legacy_sp3.c 5088.c 54a4.sp1p2.c)
	mkdir -p build
	python3 host_scene.py

build/save.inc: save_build.py ../src/main/data/data_020b476c.s ../src/main/PlayerTitle_Unlock.c $(addprefix ../src/main/func_020,097a4.c 0a014.c 0a26c.c 0a454.c 07f38.c 07278.c 2b9ec.c 2ba38.c 2bc38.c 2bc84.c 2bb20.c 2bb0c.c 2bb64.c 2ba94.c 138b8.c 07f58.c)
	mkdir -p build
	python3 save_build.py

build/dispatch.inc: dispatch.py ../src/main/data/data_020c4204.s ../src/main/data/data_020c3bc0.c $(addprefix ../src/main/func_0200,0c4c.c 0cc4.c 0d4c.c 0d9c.c 0f84.c 1540.c)
	mkdir -p build
	python3 dispatch.py

.PHONY: parity parity-wine
parity: build/native
	python3 -B tests/compare.py "$(ROM)" build/native title
	python3 -B tests/compare.py "$(ROM)" build/native skip
	python3 -B tests/compare.py "$(ROM)" build/native touch
	python3 -B tests/compare.py "$(ROM)" build/native sea
	python3 -B tests/compare.py "$(ROM)" build/native portrait
parity-wine: bundle
	python3 -B tests/compare.py "$(ROM)" build/win64/gx.exe title
	python3 -B tests/compare.py "$(ROM)" build/win64/gx.exe skip
	python3 -B tests/compare.py "$(ROM)" build/win64/gx.exe touch
	python3 -B tests/compare.py "$(ROM)" build/win64/gx.exe sea
	python3 -B tests/compare.py "$(ROM)" build/win64/gx.exe portrait

build/map_view.c build/map.inc build/map_sprites.inc build/area.inc build/resource_blocks.c &: $(addprefix ../src/overlay011/,func_ov011_021cca04.c Bg_SetScroll.c func_ov011_021cb3b4.c data_ov011_021d2fc8.c) $(addprefix ../src/main/func_0201d,620.c 710.c 738.c 6f8.c 6b4.c) ../src/overlay011/func_ov011_021ca324.c ../src/main/func_0201ef90.c ../src/overlay011/func_ov011_021cb574.c map_build.py ../src/overlay000/ov000_021ab21c.c $(addprefix ../src/overlay000/func_ov000_021ab,850.c 474.c 258.c 798.c 6ec.c 740.c 8f8.c) ../src/overlay011/func_ov011_021ceebc.c ../src/overlay011/func_ov011_021ca0c4.c
	mkdir -p build
	python3 map_build.py

build/checked-native: $(CORE_DEPS)
	$(ZIG) cc $(CM_FLAGS) -fPIE -pie -O1 -fsanitize=undefined -fno-sanitize-recover=all $(CORE) $(CM_SRC) $(PLAY_CHOICE) -o $@
.PHONY: parity-checked
parity-checked: build/checked-native
	python3 -B tests/compare.py "$(ROM)" build/checked-native title
	python3 -B tests/compare.py "$(ROM)" build/checked-native skip
	python3 -B tests/compare.py "$(ROM)" build/checked-native touch
	python3 -B tests/compare.py "$(ROM)" build/checked-native sea
	python3 -B tests/compare.py "$(ROM)" build/checked-native portrait

build/portraits.inc build/outline.inc build/event.inc build/mono.inc build/printer.inc &: $(addprefix ../src/overlay000/func_ov000_021,acaf8.c acc58.c b23b0.c b2220.c) ../src/main/func_02002ffc.c ../src/main/func_02005374.c ../src/main/func_02002c3c.c ../src/main/func_02005298.c event_build.py $(addprefix ../src/overlay000/func_ov000_021,b1444.c b2db4.c b2b08.c b2d94.c aed8c.c b26d8.c b244c.c b24a8.c b1ab4.c)
	mkdir -p build
	python3 event_build.py

.PHONY: trigger-test
trigger-test: build/trigger-test
	python3 -B tests/trigger.py
build/trigger-test: tests/trigger.c $(CORE_DEPS)
	$(CC) $(FLAGS) -fPIE -pie $(CORE) tests/trigger.c $(addprefix -Wl$(comma)--wrap=,card_sector_cost game_tick func_ov000_021af378 func_ov011_021ca664 func_ov000_021b1444) -o $@
comma := ,

.PHONY: lz-test
lz-test: build/lz-test.so
	python3 -B tests/lz.py
build/lz-test.so: lz.c
	$(CC) $(FLAGS) -fPIC -shared $< -o $@

build/read_card.inc: ../src/main/func_02038984.c
	mkdir -p build
	sed 's/\*(volatile unsigned short \*)0x04000006/(int)scanline()/g' $< > $@

KB_RUNTIME = -I$(KB_ROOT) $(filter-out main.c,$(CORE)) $(KB_TEST)
KB_DEPS = $(CORE_DEPS) $(KB_TEST) keyboard_refs.h creation.mk
build/keyboard-test: $(KB_DEPS)
	$(CC) $(FLAGS) -fPIE -pie $(KB_RUNTIME) -o $@
build/keyboard-test.exe: $(KB_DEPS)
	$(ZIG) cc -target x86_64-windows-gnu -Wl,--image-base,0x140000000 $(FLAGS) $(KB_RUNTIME) -lwinmm -lgdi32 -luser32 -o $@
.PHONY: keyboard-test keyboard-test-wine
keyboard-test: build/keyboard-test
	cd build && ./keyboard-test
keyboard-test-wine: build/keyboard-test.exe
	cd build && wine keyboard-test.exe
build/keyboard-checked: $(KB_DEPS)
	$(ZIG) cc $(FLAGS) -O1 -g -fsanitize=undefined -fno-sanitize-recover=all -fPIE -pie $(KB_RUNTIME) -o $@
.PHONY: keyboard-checked
keyboard-checked: build/keyboard-checked
	cd build && ./keyboard-checked

CM_GEN = $(addprefix build/creation/,paths.c Ov014_AddPlayerSprites.c ov014_menu.c card_files.inc)
$(CM_GEN) &: creation_build.py ../src/main/func_0202ae1c.c ../src/main/func_0202af40.c ../src/overlay014/ov014_menu.c ../src/overlay014/Ov014_AddPlayerSprites.c ../config/eur/arm9/overlays/ov014/symbols.txt
	python3 -B creation_build.py
CM_SRC = $(filter-out ../src/overlay014/Ov014_AddPlayerSprites.c,$(wildcard ../src/overlay014/Ov014_*.c)) $(addprefix ../src/overlay014/,gOv014_Menu.c gOv014_Player.c gOv014_CharaMakeSteps.c)
CM_SRC += $(word 2,$(KB_GEN)) $(filter %.c,$(CM_GEN)) creation_runtime.c $(filter-out tests/keyboard.c,$(KB_TEST))
CM_DEPS = $(CORE_DEPS) $(CM_GEN) $(CM_SRC) build/creation/game/ov014_core.h keyboard_refs.h creation.mk tests/character_scene.c
CM_RUNTIME = -Ibuild/creation -I$(KB_ROOT) $(filter-out main.c,$(CORE)) $(CM_SRC) tests/character_scene.c
build/character-checked: $(CM_DEPS)
	$(ZIG) cc -Ibuild/creation $(FLAGS) -O1 -g -fsanitize=undefined -fno-sanitize-recover=all -fPIE -pie $(CM_RUNTIME) -o $@
build/character-native: $(CM_DEPS)
	$(CC) -Ibuild/creation $(FLAGS) -fPIE -pie $(CM_RUNTIME) -o $@
build/character.exe: $(CM_DEPS)
	$(ZIG) cc -target x86_64-windows-gnu -Ibuild/creation $(FLAGS) $(CM_RUNTIME) -lwinmm -lgdi32 -luser32 -o $@

.PHONY: keyboard-parity character-parity
keyboard-parity: build/keyboard-test build/keyboard-test.exe build/keyboard-checked
	python3 -B tests/keyboard_parity.py "$(ROM)" $^
character-parity: build/character-native build/character.exe build/character-checked
	python3 -B tests/character_parity.py "$(ROM)" $^

CM_FLAGS = -DGX_CHARACTER -Ibuild/creation -I$(KB_ROOT) $(FLAGS)
build/native build/gx.exe build/checked-native: $(CM_GEN) $(CM_SRC) build/creation/game/ov014_core.h keyboard_refs.h creation.mk
# Keep the negative dispatch test against a build without the character objects.
build/unbound: $(CORE_DEPS)
	$(CC) $(FLAGS) -fPIE -pie $(CORE) -o $@
.PHONY: unbound-test
unbound-test: build/unbound
	python3 -B tests/end_chapter.py $<
.PHONY: character-route
character-route: build/native build/checked-native bundle
	python3 -B tests/character_route.py build/native build/checked-native build/win64/gx.exe

CHOICE_GEN = build/choice_cursor.c build/choice_move.c build/choice_widget.c build/choice_init.c build/choice_input.c build/choice_draw.c build/choice_center.c build/0201d530.c
CHOICE_SRC = build/choice_setup.c build/choice_tick.c ../src/main/data_020b4748.c $(addprefix ../src/overlay000/data_ov000_021b,55dc.c 5600.c 561c.c 5650.c) $(addprefix ../src/overlay000/func_ov000_021ac,810.c 834.c) text_bg.c build/choice_message.c ../src/overlay000/func_ov000_021b1af8.c $(CHOICE_GEN) ../src/main/func_02001cd0.c ../src/main/func_02001e94.c ../src/overlay000/func_ov000_021adf18.c ../src/overlay000/func_ov000_021ac7dc.c $(addprefix ../src/overlay000/func_ov000_021,ae4d8.c ae654.c b2208.c b2214.c) ../src/overlay000/ov000_021ae48c.c ../src/overlay000/ov000_021ac770.c
$(CHOICE_GEN) &: choice_build.py ../src/overlay000/func_ov000_021ae510.c ../src/overlay000/func_ov000_021ad49c.c choice_widget.h $(addprefix ../src/overlay000/func_ov000_021b,3314.c 33d8.c 33f8.c 3414.c 342c.c 3474.c 3544.c) ../src/overlay000/func_ov000_021ae2cc.c ../src/main/func_0201d530.c ../src/overlay000/func_ov000_021adfc4.c ../src/overlay000/func_ov000_021add24.c ../src/overlay000/func_ov000_021ae394.c ../src/overlay000/func_ov000_021ae69c.c
	mkdir -p build
	python3 -B choice_build.py
CHOICE_TEST = $(filter-out main.c script_vm.c,$(CORE)) $(CM_SRC) $(CHOICE_SRC) tests/choice.c
build/choice-checked: $(CORE_DEPS) $(CM_GEN) $(CM_SRC) build/creation/game/ov014_core.h keyboard_refs.h creation.mk $(CHOICE_SRC) tests/choice.c
	$(ZIG) cc $(CM_FLAGS) -O1 -g -fsanitize=undefined -fno-sanitize-recover=all -fPIE -pie $(CHOICE_TEST) -o $@
build/choice.exe: $(CORE_DEPS) $(CM_GEN) $(CM_SRC) build/creation/game/ov014_core.h keyboard_refs.h creation.mk $(CHOICE_SRC) tests/choice.c
	$(ZIG) cc -target x86_64-windows-gnu $(CM_FLAGS) $(CHOICE_TEST) -lwinmm -lgdi32 -luser32 -o $@
.PHONY: choice-input
choice-input: build/choice-checked build/choice.exe
	cd build && ./choice-checked && wine choice.exe

build/font_load.inc: font_build.py ../src/main/func_02001b18.c ../src/main/func_0200197c.c
	mkdir -p build
	python3 -B font_build.py

build/choice_message.c: choice_message.py $(addprefix ../src/main/func_0202,c334.c c3c8.c c44c.c) $(addprefix ../src/overlay000/func_ov000_021b,1e40.c 21b8.c 2198.c)
	mkdir -p build
	python3 -B choice_message.py

# Only the first caller declares the file pointer as a DS int.
build/icon_type.c: ../src/overlay002/func_ov002_022aaf38.c
	mkdir -p build
	sed 's/extern int func_02006c0c/extern void *func_02006c0c/' $< >$@
ICON_SRC = build/icon_type.c $(addprefix ../src/overlay002/func_ov002_022,aaf8c.c aafe4.c ab038.c) duel_records.c build/duel_records.S tests/duel_icons.c
ICON_TEST = $(filter-out main.c,$(CORE)) $(ICON_SRC)
build/icon-checked build/icon.exe: $(CORE_DEPS) $(ICON_SRC) build/duel_records.h
build/icon-checked:
	$(ZIG) cc $(FLAGS) -O1 -g -fsanitize=undefined -fno-sanitize-recover=all -fPIE -pie $(ICON_TEST) -o $@
build/icon.exe:
	$(ZIG) cc -target x86_64-windows-gnu $(FLAGS) $(ICON_TEST) -lwinmm -lgdi32 -luser32 -o $@
.PHONY: duel-icons
duel-icons: build/icon-checked build/icon.exe
	cd build && ./icon-checked && wine icon.exe

.PHONY: choice-reference
choice-reference: build/choice-checked build/choice.exe
	python3 -B tests/choice_reference.py "$(ROM)" 0
	python3 -B tests/choice_reference.py "$(ROM)" 1 $^

build/bg_map.inc: ../src/main/func_0201da1c.c
	mkdir -p build
	sed -e '/^extern /d' -e 's/(int)src/(const u8 *)src/g' -e 's/(u16 \*)Task_PostLocked((void \*)0x2000,4,0)/malloc(0x2000); if (!buf) abort()/' -e 's/Task_InvokeLocked(buf)/free(buf)/' -e 's/_u32_div_f(o->offset, (o->mode + 1) << 5)/o->offset \/ ((o->mode + 1) << 5)/' $< >$@
build/choice-checked build/choice.exe: build/bg_map.inc

build/choice_tick.c build/choice_setup.c &: choice_window.py ../src/overlay000/func_ov000_021ae95c.c ../src/overlay000/func_ov000_021ad660.c
	mkdir -p build
	python3 -B choice_window.py

PLAY_CHOICE = $(CHOICE_SRC) choice_runtime.c ../src/overlay000/ov000_021af338.c ../src/overlay000/func_ov000_021b1bdc.c
build/native build/checked-native build/gx.exe: CM_FLAGS += -DGX_CHOICE
build/native build/checked-native build/gx.exe: $(PLAY_CHOICE) build/bg_map.inc
