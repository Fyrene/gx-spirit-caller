include pc.mk
.PHONY: title-test
title-test: $(OUT)/host/title-test $(OUT)/win64/title-test.exe
	$(OUT)/host/title-test
	$(WINE) $(OUT)/win64/title-test.exe
$(OUT)/host/title-test: tests/title_palette.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/title-test.exe: tests/title_palette.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@

.PHONY: title-run
title-run: $(OUT)/host/title-run $(OUT)/win64/title-run.exe
$(OUT)/host/title-run: tests/title_run.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/title-run.exe: tests/title_run.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
