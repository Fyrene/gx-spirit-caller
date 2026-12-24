# Used only in the private archive. The default comparison retains all guards.
include Makefile
variant = $(subst build/ov011_021cfbcc.c,build/island_transition.c,$(CORE)) $(CM_SRC) $(PLAY_CHOICE) ../../../island_io.c
build/island_transition.c: ../../../trigger_build.py
	python3 -B ../../../trigger_build.py --island
build/island: $(CORE_DEPS) build/island_transition.c ../../../build/island-x86_64-linux-gnu.obj ../../../island_io.c
	$(CC) $(CM_FLAGS) -fPIE -pie $(variant) ../../../build/island-x86_64-linux-gnu.obj -o $@
build/win64/island.exe: $(CORE_DEPS) build/island_transition.c ../../../build/island-x86_64-windows-gnu.obj ../../../island_io.c
	$(ZIG) cc -target x86_64-windows-gnu $(CM_FLAGS) $(variant) ../../../build/island-x86_64-windows-gnu.obj -lwinmm -lgdi32 -luser32 -o $@
build/island build/win64/island.exe: CM_FLAGS += -DGX_CHOICE
build/island build/win64/island.exe: $(PLAY_CHOICE) build/bg_map.inc ../../../replay_island.mk
