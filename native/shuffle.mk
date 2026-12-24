include duel_probe.mk
shuf_all = tests/first_shuffle.c build/duel_storage.S build/duel-main.S mi34.c build/pile-abi/func_ov002_0229ec04.c duel_records.c build/duel_records.S ../libs/nitro/func_ov002_0229cd4c.legacy.c build/command_hook.c $(addprefix ../src/overlay002/,$(addsuffix .c,$(shuf_src)))
build/shuffle: build/shuffle-x86_64-linux-gnu.obj $(shuf_all)
	$(ZIG) cc $(flags) $(checked) -pie -Isdk34 -I. -I../include -I../libs/nitro/include $^ -o $@
build/shuffle.exe: build/shuffle-x86_64-windows-gnu.obj $(shuf_all)
	$(win) $(flags) -Isdk34 -I. -I../include -I../libs/nitro/include $^ -o $@
