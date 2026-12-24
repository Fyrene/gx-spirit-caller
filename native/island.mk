sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
build/island-%.obj: island_runtime.c island_calls.h people_calls.h map_host.h probe_dce.py island.mk $(wildcard ../src/overlay011/*.c)
	$(ZIG) cc -target $* -g0 -O3 -fno-strict-aliasing $(sdk) -DISLAND_RUNTIME -S -emit-llvm island_runtime.c -o build/island-$*.ll
	python3 -B probe_dce.py build/island-$*.ll $@ func_ov011_021cabbc native_open_view native_map_choice native_island_move native_island_vblank native_island_goal native_island_scroll native_area_grid native_close_grid Ov011_CreatePathFinder Ov011_GetSearch Ov011_GetTile Ov011_GetTileDistance Ov011_GetFreeNeighbours Ov011_GetStepCost Ov011_IsSearchStopped
include map_probe.mk
nav = grid_owner.c ../src/main/Duelist_GetState.c $(filter-out runtime_div.c mi34.c,$(search_src)) affine.c ../src/overlay011/gOv011_ButtonLooks.c ../src/main/SpriteList_MakeMatrix.c ../src/main/func_0208bf8c.legacy.c ../src/main/SysWork_AddTime.c ../src/main/SysWork_SetTime.c ../src/main/SysWork_GetTime.c $(filter-out map_bgdt.c ../src/main/GraphicsFile_%.c,$(graphics))
define platform
nav_$(1) = $$(addprefix build/$(1)/,$$(notdir $$(nav:.c=.o)))
build/$(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(ZIG) cc -target $(1) -fPIC -g0 -O2 -fno-strict-aliasing $$(sdk) -DISLAND_RUNTIME -DNNS_G2dTickCellAnimation=island_tick_cell $$(if $$(filter grid_owner.c,$$<),,-DTask_InvokeLocked=release_path_memory) -c $$< -o $$@
build/$(1)/navigation.a: $$(nav_$(1))
	$$(ZIG) ar rcs $$@ $$^
endef
vpath %.c ../src/main ../src/overlay000 ../libs/nitro
build/x86_64-linux-gnu/Duelist_GetState.o build/x86_64-windows-gnu/Duelist_GetState.o: sdk += -DDuelist_GetPerson=func_02019210
$(eval $(call platform,x86_64-linux-gnu))
$(eval $(call platform,x86_64-windows-gnu))
.PHONY: navigation
navigation: fixture build/x86_64-linux-gnu/navigation.a build/x86_64-windows-gnu/navigation.a
	cp build/areas.bin build/pictures.bin build/area_paths.bin build/routes.bin build/replay/native/build/
	cp build/areas.bin build/pictures.bin build/area_paths.bin build/routes.bin build/replay/native/build/win64/
build/affine.inc: affine_build.py ../libs/nitro/G2x_SetBGyAffine_.legacy.c
	python3 -B affine_build.py
affine_objects = build/x86_64-linux-gnu/affine.o build/x86_64-windows-gnu/affine.o
$(affine_objects): sdk := -I. $(sdk)
$(affine_objects): build/affine.inc
vpath gOv011_ButtonLooks.c ../src/overlay011
build/x86_64-linux-gnu/SpriteList_MakeMatrix.o build/x86_64-windows-gnu/SpriteList_MakeMatrix.o: sdk += -DgSinCosTable=data_020bef80
build/x86_64-linux-gnu/grid_owner.o build/x86_64-windows-gnu/grid_owner.o: map_host.h
