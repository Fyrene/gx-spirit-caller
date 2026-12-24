build/matrix_commands.c build/G3i_OrthoW_.c build/G3i_PerspectiveW_.c build/G3i_LookAt_.c build/camera_scene.c &: camera_build.py ../src/main/G3_MultMtx33.c ../src/main/G3_MultMtx43.c ../src/main/G3X_GetVectorMtx.legacy.c ../src/main/func_02023a68.c $(wildcard ../src/main/G3i_*.legacy.c)
	mkdir -p build
	python3 -B camera_build.py
