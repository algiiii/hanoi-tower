MAKE = make

all: build_engine build_client

build_engine: 
	$(MAKE) -C engine all

build_client: build_engine
	$(MAKE) -C client all

# --- CROSS COMPILATION WINDOWS ---
cross_win:
	# 1. Compila ENGINE (DLL)
	# Passiamo INC per includere GLM e FreeGLUT dalla cartella dependencies
	# Passiamo LIBS_LINUX per linkare la libreria FreeGLUT corretta (versione x64)
	$(MAKE) -C engine all \
		CXX=x86_64-w64-mingw32-g++ \
		INC="-I../dependencies -I../dependencies/freeglut/include" \
		LIBS_LINUX="-L../dependencies/freeglut/lib/x64 -lfreeglut -lopengl32 -lglu32" \
		OUT_DEBUG="bin/Debug/engine.dll" \
		OUT_RELEASE="bin/Release/engine.dll" \
		EXTRA_FLAGS="-D_WINDOWS -DENGINE_EXPORTS"

	# 2. Compila CLIENT (EXE)
	# Nota: INC include anche ../engine per trovare engine.h
	$(MAKE) -C client all \
		CXX=x86_64-w64-mingw32-g++ \
		INC="-I../engine -I../dependencies -I../dependencies/freeglut/include" \
		LIBS="-L../engine/bin/Debug -lengine -L../dependencies/freeglut/lib/x64 -lfreeglut -lopengl32 -lglu32" \
		OUT_DEBUG="bin/Debug/client.exe" \
		OUT_RELEASE="bin/Release/client.exe"

clean: clean_engine clean_client

clean_engine: 
	$(MAKE) -C engine clean

clean_client: 
	$(MAKE) -C client clean

.PHONY: all build_engine build_client cross_win clean clean_engine clean_client