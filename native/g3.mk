g3_init = g3_init.c build/g3_storage.S build/NNS_G3dGlbInit.legacy_sp3.c
g3_calls = $(addprefix build/NNS_G3dGlb,LightVector.legacy_sp3.c LightColor.c MaterialColorDiffAmb.c MaterialColorSpecEmi.c GetInvV.legacy_sp3.c)
$(filter build/%,$(g3_init)) $(g3_calls) &: g3_storage.py $(wildcard ../src/main/NNS_G3dGlb*.c) ../config/eur/arm9/symbols.txt $(wildcard ../src/main/bss/data_main_bss_5_*.s) $(wildcard ../src/main/data/data_021a19*.c)
	mkdir -p build
	python3 -B g3_storage.py
build/gfd.c: gfd_build.py gfd.h ../config/eur/arm9/relocs.txt $(wildcard ../src/main/NNS*Gfd*Frm*Vram*.c) ../src/main/NNSi_GfdSetTexNrmSearchArray.legacy_sp3.c
	mkdir -p build
	python3 -B gfd_build.py "$(ROM)"
