include pc.mk

$(OUT)/host/solo-items: tests/solo_items.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/solo-items.exe: tests/solo_items.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/host/solo-endings: tests/solo_endings.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/solo-endings.exe: tests/solo_endings.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
