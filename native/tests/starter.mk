include pc.mk
.PHONY: starter-test
starter-test: $(OUT)/host/starter $(OUT)/win64/starter.exe
	cd build && "$(abspath $(OUT)/host/starter)" "$(abspath $(ROM))" "$(abspath $(IMAGE))" $(if $(INITIAL),"$(abspath $(INITIAL))")
	cd build && $(WINE) "$(abspath $(OUT)/win64/starter.exe)" "Z:$(abspath $(ROM))" "Z:$(abspath $(IMAGE))" $(if $(INITIAL),"Z:$(abspath $(INITIAL))")
$(OUT)/host/starter: tests/starter.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/starter.exe: tests/starter.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
