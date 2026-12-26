# Optional reproducible link of the same native objects. Keep the ordinary
# PE with CodeView metadata available for diagnostics.
include pc.mk

.PHONY: release-windows
release-windows: $(OUT)/win64/duel_window.o $(OUT)/win64/effect_output.o $(OUT)/win64/libgxpc.a
	@test -n "$(SOURCE_DATE_EPOCH)" || { echo "Set SOURCE_DATE_EPOCH to the source revision time" >&2; exit 1; }
	$(WINCC) $(LDFLAGS) -s $^ -lm -luser32 -lgdi32 -lwinmm -o $(OUT)/win64/gx-duel-release.exe
