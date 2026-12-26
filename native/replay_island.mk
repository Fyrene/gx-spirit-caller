# Used only in the private archive. The default comparison retains all guards.
include Makefile
local_sources = scene.c native.c script_vm.c runtime_abi.c oam.c window.c io_clock.c video_memory.c host_text.c overlay.c card.c main.c dispatch.c event.c map.c host2d.c trigger.c
variant = $(addprefix build/variant/,$(local_sources)) build/island_prepare.c build/island_arrival.c build/island_transition.c build/island_exit.c build/island_story.c $(filter-out $(local_sources) build/0201d4b4.c scene_state.c save_state.c ../src/main/func_02018a2c.c ../src/main/func_0201bddc.c build/ov011_021cffe4.c build/ov011_021cf640.c build/ov011_021cfbcc.c build/ov011_021d0938.c build/ov011_021d0ffc.c build/02000fc8.c build/0201c6a0.c build/020186c8.c,$(CORE)) $(CM_SRC) $(filter-out choice_runtime.c build/0201d530.c build/choice_tick.c,$(PLAY_CHOICE)) build/variant/choice_tick.c build/variant/choice_runtime.c ../../../island_io.c
build/island_prepare.c build/island_arrival.c build/island_transition.c build/island_exit.c build/island_story.c &: ../../../trigger_build.py
	python3 -B ../../../trigger_build.py --island
build/island: $(CORE_DEPS) build/island_prepare.c build/island_arrival.c build/island_transition.c build/island_exit.c build/island_story.c ../../../build/init-x86_64-linux-gnu.obj ../../../build/janken-x86_64-linux-gnu.obj ../../../build/owner03-x86_64-linux-gnu.obj ../../../build/island-x86_64-linux-gnu.obj ../../../build/x86_64-linux-gnu/navigation.a ../../../island_io.c
	$(CC) $(CM_FLAGS) -fPIE -pie $(variant) ../../../build/init-x86_64-linux-gnu.obj ../../../build/janken-x86_64-linux-gnu.obj ../../../build/owner03-x86_64-linux-gnu.obj ../../../build/island-x86_64-linux-gnu.obj ../../../build/x86_64-linux-gnu/navigation.a -lm -o $@
build/win64/island.exe: $(CORE_DEPS) build/island_prepare.c build/island_arrival.c build/island_transition.c build/island_exit.c build/island_story.c ../../../build/init-x86_64-windows-gnu.obj ../../../build/janken-x86_64-windows-gnu.obj ../../../build/owner03-x86_64-windows-gnu.obj ../../../build/island-x86_64-windows-gnu.obj ../../../build/x86_64-windows-gnu/navigation.a ../../../island_io.c
	$(ZIG) cc -target x86_64-windows-gnu $(CM_FLAGS) $(variant) ../../../build/init-x86_64-windows-gnu.obj ../../../build/janken-x86_64-windows-gnu.obj ../../../build/owner03-x86_64-windows-gnu.obj ../../../build/island-x86_64-windows-gnu.obj ../../../build/x86_64-windows-gnu/navigation.a -lwinmm -lgdi32 -luser32 -o $@
build/island build/win64/island.exe: CM_FLAGS += -DGX_CHOICE -DGX_MAP_QUEUE
build/island build/win64/island.exe: build/variant/choice_runtime.c $(PLAY_CHOICE) build/bg_map.inc ../../../replay_island.mk
build/island build/win64/island.exe: $(addprefix build/variant/,$(local_sources))
build/variant/%.c: ../../../%.c
	mkdir -p build/variant
	cp $< $@

# Tests link against the same providers with an isolated memory-only entry.
inspect_sources = $(addprefix build/variant/,host_text.c host2d.c map.c)
inspect_units = $(patsubst build/variant/%,build/variant/check_%,$(inspect_sources))
build/variant/check_%.c: build/variant/%.c
	printf '#define GX_PLACEMENT_TEST\n#include "%s.c"\n' '$*' > $@
placement_test = $(filter-out build/variant/main.c $(inspect_sources),$(variant)) build/variant/placement_unit.c $(inspect_units) ../../../tests/trace_action.c
build/placement-test build/win64/placement-test.exe: $(inspect_units) ../../../tests/trace_action.c
build/variant/placement_unit.c: ../../../tests/placement_unit.c build/variant/main.c ../../../tests/duel_init.inc
	cp $< $@
build/placement-test: ../../../build/control-x86_64-linux-gnu.obj ../../../build/owner03-x86_64-linux-gnu.obj ../../../build/check-x86_64-linux-gnu.obj ../../../build/story-test-x86_64-linux-gnu.obj build/island build/variant/placement_unit.c
	$(CC) $(CM_FLAGS) -DGX_CHOICE -DGX_MAP_QUEUE -fPIE -pie $(placement_test) ../../../build/control-x86_64-linux-gnu.obj ../../../build/owner03-x86_64-linux-gnu.obj ../../../build/check-x86_64-linux-gnu.obj ../../../build/story-test-x86_64-linux-gnu.obj ../../../build/island-x86_64-linux-gnu.obj ../../../build/x86_64-linux-gnu/navigation.a -lm -o $@
build/win64/placement-test.exe: ../../../build/control-x86_64-windows-gnu.obj ../../../build/owner03-x86_64-windows-gnu.obj ../../../build/check-x86_64-windows-gnu.obj ../../../build/story-test-x86_64-windows-gnu.obj build/win64/island.exe build/variant/placement_unit.c
	$(ZIG) cc -target x86_64-windows-gnu $(CM_FLAGS) -DGX_CHOICE -DGX_MAP_QUEUE $(placement_test) ../../../build/control-x86_64-windows-gnu.obj ../../../build/owner03-x86_64-windows-gnu.obj ../../../build/check-x86_64-windows-gnu.obj ../../../build/story-test-x86_64-windows-gnu.obj ../../../build/island-x86_64-windows-gnu.obj ../../../build/x86_64-windows-gnu/navigation.a -lwinmm -lgdi32 -luser32 -o $@

build/variant/host2d.c: build/variant/scroll_bg.h
build/variant/scroll_bg.h: ../../../scroll_bg.h
	mkdir -p build/variant
	cp $< $@

build/variant/room_dispatch.inc: build/dispatch.inc ../../../room_dispatch.py
	mkdir -p build/variant
	python3 -B ../../../room_dispatch.py
build/variant/dispatch.c: build/variant/room_dispatch.inc

../../../build/font_table.inc ../../../build/font_requests.inc &: build/font.inc ../../../room_fonts.py ../../../../src/main/Text_LoadFonts.c ../../../../config/eur/arm9/relocs.txt
	cd ../../.. && python3 -B room_fonts.py "$(abspath $(ROM))"
build/island build/win64/island.exe: ../../../build/font_table.inc ../../../build/font_requests.inc

build/variant/video_memory.c: build/variant/video_transfer.h build/variant/video_banks.h
build/variant/video_banks.h: ../../../video_banks.h
	mkdir -p build/variant
	cp $< $@
build/variant/video_transfer.h: ../../../video_transfer.h
	mkdir -p build/variant
	cp $< $@

build/variant/io_clock.c: build/variant/card_task.inc
build/variant/card_task.inc: ../../../card_task.inc
	mkdir -p build/variant
	cp $< $@

build/island build/win64/island.exe: build/variant/choice_tick.c
build/variant/choice_tick.c: ../../../choice_window.py ../src/overlay000/func_ov000_021ae95c.c
	mkdir -p build/variant
	python3 -B ../../../choice_window.py --island
build/island build/win64/island.exe: ../../../build/effect.inc
build/variant/runtime_abi.c: build/variant/runtime_div.c
build/variant/script_vm.c: build/vm_1444.inc
build/variant/host2d.c: ../../../text_bg_upload.h
