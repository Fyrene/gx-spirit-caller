sdk = -I../include -I../libs/nitro/include -I../libs/runtime/include
build/island-%.obj: island_runtime.c map_host.h probe_dce.py
	$(ZIG) cc -target $* -g0 -O3 -fno-strict-aliasing $(sdk) -S -emit-llvm island_runtime.c -o build/island-$*.ll
	python3 -B probe_dce.py build/island-$*.ll $@ native_open_view
