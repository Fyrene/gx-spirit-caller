graphics = matrix_copy.c route_io.c map_bgdt.c ../src/main/GraphicsFile_FindBlock.c ../src/main/GraphicsFile_GetBackgroundTiles.c
src = ../src/overlay011
units = map_probe.c $(addprefix $(src)/,ov011_scroll.c ov011_hit_map.c ov011_goal.c ov011_input.c gOv011_AreaWidths.c)
opts = -I../include -I../libs/nitro/include -I../libs/runtime/include -ffunction-sections -fdata-sections -Wl,--gc-sections
.PHONY: probe probe-win
probe: fixture
	$(ZIG) cc -fsanitize=undefined -fno-sanitize-recover=all -fPIE -r -nostdlib $(filter -I%,$(opts)) $(graphics) $(search_src) probe_io.c -o build/probe_io.o
	mkdir -p build
	$(ZIG) cc -fPIE -pie -O1 -fsanitize=undefined -fno-sanitize-recover=all $(opts) -include map_host.h $(units) build/probe_io.o -o build/map-probe
	./build/map-probe
probe-win: fixture
	mkdir -p build
	$(ZIG) cc -target x86_64-windows-gnu -g0 -O1 $(filter -I%,$(opts)) -S -emit-llvm map_probe_win.c -o build/probe.ll
	python3 -B probe_dce.py build/probe.ll build/internal.obj main Ov011_CreatePathFinder Ov011_GetSearch Ov011_GetTile Ov011_GetTileDistance Ov011_GetFreeNeighbours Ov011_GetStepCost Ov011_IsSearchStopped
	$(ZIG) cc -target x86_64-windows-gnu -O2 $(filter -I%,$(opts)) build/internal.obj map_owner.c grid_owner.c $(graphics) $(search_src) probe_io.c -o build/map-probe.exe
	wine build/map-probe.exe
.PHONY: fixture
fixture:
	mkdir -p build
	python3 -B probe_resource.py "$(ROM)"
units += route_probe.c $(addprefix $(src)/,ov011_map_tables.c gOv011_AreaDistances.c ov011_player.c ov011_path.c)
graphics += host_fx.c $(addprefix ../src/main/,VEC_Add.c VEC_Subtract.c MTX_Concat44.legacy.c MTX_TransApply44.legacy.c func_0208bfa8.legacy.c)
graphics += $(addprefix ../src/overlay000/Ov000_,$(addsuffix .c,InitPath ReservePathPoints AddPathPoint AppendPathPoint FinishPath FindPathTangents SmoothPathTangents ScalePathTangents FindStartTangent FindEndTangent FindPathPoint FindCurvePoint GetPathLength MeasurePath GetPathPoint FreePath))
units += $(src)/ov011_people.c $(src)/Ov011_AnimatePeople.c
graphics += map_nanr.c $(addprefix ../src/main/,SequenceEdgeHandle_.legacy_sp3.c NNS_G2dResetAnimCtrlState.legacy.c func_020a6d48.c)
units += grid_probe.c map_owner.c grid_owner.c $(src)/ov011_walk_grid.c
search_src = grid_clock.c runtime_div.c mi34.c $(addprefix ../src/overlay000/Ov000_,$(addsuffix .c,InitRouteFinder SearchRoute InitSearch FreeSearch BuildRoute PopOpenNode PushOpenNode ResortOpenNodes IsOpenListEmpty FindNode FindOrAddNode GetParentNode IsGoal))
