sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
build/island-%.obj: island_runtime.c island_calls.h map_host.h probe_dce.py
	$(ZIG) cc -target $* -g0 -O3 -fno-strict-aliasing $(sdk) -DISLAND_RUNTIME -S -emit-llvm island_runtime.c -o build/island-$*.ll
	python3 -B probe_dce.py build/island-$*.ll $@ native_open_view native_island_choice native_island_move native_island_vblank
include map_probe.mk
nav = $(filter-out map_bgdt.c ../src/main/GraphicsFile_%.c,$(graphics))
define platform
nav_$(1) = $$(addprefix build/$(1)/,$$(notdir $$(nav:.c=.o)))
build/$(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -fPIC -g0 -O2 -fno-strict-aliasing $$(sdk) -DISLAND_RUNTIME -DNNS_G2dTickCellAnimation=island_tick_cell -DTask_InvokeLocked=release_path_memory -c $$< -o $$@
build/$(1)/navigation.a: $$(nav_$(1))
	$$(ZIG) ar rcs $$@ $$^
endef
vpath %.c ../src/main ../src/overlay000
$(eval $(call platform,x86_64-linux-gnu))
$(eval $(call platform,x86_64-windows-gnu))
.PHONY: navigation
navigation: fixture build/x86_64-linux-gnu/navigation.a build/x86_64-windows-gnu/navigation.a
	cp build/area_paths.bin build/routes.bin build/replay/native/build/
	cp build/area_paths.bin build/routes.bin build/replay/native/build/win64/
