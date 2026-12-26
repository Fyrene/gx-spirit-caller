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

include pc/phase_units.mk
queue_sources = build/queue-draw.c build/screen-inline.c build/queue-busy.c pc/command_queue.c pc/command_activation.c pc/command_life.c $(addprefix $(screen_src)/Ov002_Command,GainLifePoints.c LoseLifePoints.c SetSlotFlag.c ClearSlotFlagOne.c MoveCardFromSlot.c) tests/queue_bridge.c $(screen_src)/Ov002_CommandStartDuel.c $(screen_src)/Ov002_EnterPhase.c $(addprefix $(screen_src)/,$(addsuffix .c,$(phase_units))) $(screen_src)/Ov002_CommandHighlightCard.c $(screen_src)/func_ov002_021b1254.c $(screen_src)/Ov002_CommandPlaceSpellOrTrap.c $(screen_src)/Ov002_CommandSetPlayerFlag.c
build/queue-hand.c build/queue-draw.c build/queue-busy.c build/queue-copy.c &: queue_abi.py build/busy-inline.c $(addprefix $(screen_src)/,func_ov002_0229cd70.c Ov002_RunCommandQueue.c Ov002_DispatchCommand.c Ov002_AddToHand.c Ov002_CommandDrawCards.c)
	python3 -B queue_abi.py
build/queue-%.obj: $(queue_sources) pc/command_queue.h pc/phase_units.mk probe_dce.py shuffle_units.mk
	@set -e; for src in $(queue_sources); do \
		$(ZIG) cc -target $* -O2 -fno-strict-aliasing -DSound_PlayMusic=func_020373cc -I../include -I../libs/nitro/include -S -emit-llvm $$src -o build/$*-queue-$$(basename $$src).ll; done
	python3 -B probe_dce.py build/$*-queue-screen-inline.c.ll $@ Ov002_RunCommandQueue func_ov002_021b1254 $(foreach u,$(filter-out build/screen-inline.c,$(queue_sources)),--link=build/$*-queue-$(notdir $(u)).ll)
