include pc.mk
.PHONY: title-test
title-test: $(OUT)/host/title-test $(OUT)/win64/title-test.exe
	$(OUT)/host/title-test
	$(WINE) $(OUT)/win64/title-test.exe
$(OUT)/host/title-test: tests/title_palette.c $(OUT)/host/libgxpc.a
	$(CC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/title-test.exe: tests/title_palette.c $(OUT)/win64/libgxpc.a
	$(WINCC) -iquote ../include $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
