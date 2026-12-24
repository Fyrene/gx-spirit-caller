src = ../src/overlay011
units = map_probe.c $(addprefix $(src)/,ov011_scroll.c ov011_hit_map.c ov011_goal.c ov011_input.c gOv011_AreaWidths.c)
opts = -I../include -I../libs/nitro/include -I../libs/runtime/include -include map_host.h -ffunction-sections -fdata-sections -Wl,--gc-sections
.PHONY: probe probe-win
probe: fixture
	$(ZIG) cc -fPIE -c probe_io.c -o build/probe_io.o
	mkdir -p build
	$(ZIG) cc -fPIE -pie -O1 -fsanitize=undefined -fno-sanitize-recover=all $(opts) $(units) build/probe_io.o -o build/map-probe
	./build/map-probe
probe-win: fixture
	mkdir -p build
	$(ZIG) cc -target x86_64-windows-gnu -g0 -O1 $(filter -I%,$(opts)) -S -emit-llvm map_probe_win.c -o build/probe.ll
	python3 -B probe_dce.py build/probe.ll build/internal.obj
	$(ZIG) cc -target x86_64-windows-gnu -O2 build/internal.obj probe_io.c -o build/map-probe.exe
	wine build/map-probe.exe
.PHONY: fixture
fixture:
	mkdir -p build
	python3 -B probe_resource.py "$(ROM)"
