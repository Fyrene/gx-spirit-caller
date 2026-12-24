shuf_src = func_ov002_021ae7b8 func_ov002_0229cd5c func_ov002_021ba834 Ov002_ShuffleDeck Ov002_Random Ov002_SwapCardWords func_ov002_021b009c func_ov002_021b085c ov002_0229cd44 ov002_0229cd54 Ov002_AppendStoredCommand Ov002_QueueCommand func_ov002_022b3760 func_ov002_0229e64c func_ov002_0229e5a0 func_ov002_021b00e8 func_ov002_021c988c func_ov002_0229d184 func_ov002_0229d2ec func_ov002_022a6e04 Ov002_GetRawCardIdAt Ov002_IsHandOpen Ov002_SlotHasEffectValue func_ov002_0229ea40 func_ov002_0229dbc8 data_ov002_022ca390 data_ov002_022ca468 data_ov002_022ca470
screen_src = ../src/overlay002
build/screen-inline.c build/busy-inline.c build/screen-abi/func_ov002_0229ade0.c &: screen_abi.py $(screen_src)/func_ov002_022a8668.c $(screen_src)/func_ov002_0229ade0.c $(screen_src)/Ov002_IsScreenCommandBusy.c $(screen_src)/ov002_core.h
	python3 -B screen_abi.py
build/first-shuffle.c build/pile-abi/func_ov002_0229ec04.c &: duel_piles.py ../src/overlay002/func_ov002_0229ec04.c ../src/overlay002/func_ov002_021ae89c.c $(ROM)
	python3 -B duel_piles.py "$(ROM)"
build/shuffle-%.obj: build/screen-inline.c build/first-shuffle.c probe_dce.py
	$(ZIG) cc -target $* -O2 -fno-strict-aliasing -S -emit-llvm build/screen-inline.c -o build/$*-screen-shuffle.ll
	$(ZIG) cc -target $* -O2 -fno-strict-aliasing -I../include -I../libs/nitro/include -S -emit-llvm build/first-shuffle.c -o build/$*-first-shuffle.ll
	python3 -B probe_dce.py build/$*-screen-shuffle.ll $@ func_ov002_021ae89c --link=build/$*-first-shuffle.ll
build/command_hook.c: duel_hook.py ../libs/nitro/func_ov002_0229cd40.legacy.c
	python3 -B duel_hook.py
