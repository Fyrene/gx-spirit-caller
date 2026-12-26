include pc.mk
.PHONY: backup-tests
backup-tests: $(OUT)/host/backup-test $(OUT)/win64/backup-test.exe
$(OUT)/host/backup-test: tests/backup_test.c $(OUT)/host/libgxpc.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
$(OUT)/win64/backup-test.exe: tests/backup_test.c $(OUT)/win64/libgxpc.a
	$(WINCC) $(CPPFLAGS) $(CFLAGS) $^ -lm -o $@
