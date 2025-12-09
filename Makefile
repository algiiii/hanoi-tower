MAKE = make

all: build_engine build_client

build_engine: 
	$(MAKE) -C engine all

build_client: build_engine
	$(MAKE) -C client all

# --- CROSS COMPILATION WINDOWS ---
cross_win:
	# 1. Compila ENGINE per Windows (DLL)
	# Sovrascriviamo il compilatore (CXX), le librerie (LIBS) e le definizioni preprocessore
	$(MAKE) -C engine all \
		CXX=x86_64-w64-mingw32-g++ \
		LIBS_LINUX="-lopengl32 -lglu32 -lfreeglut" \
		OUT_DEBUG="bin/Debug/engine.dll" \
		OUT_RELEASE="bin/Release/engine.dll" \
		EXTRA_FLAGS="-D_WINDOWS -DENGINE_EXPORTS"

	# 2. Compila CLIENT per Windows (EXE)
	$(MAKE) -C client all \
		CXX=x86_64-w64-mingw32-g++ \
		LIBS="-L../engine/bin/Debug -lengine -lopengl32 -lglu32 -lfreeglut" \
		OUT_DEBUG="bin/Debug/client.exe" \
		OUT_RELEASE="bin/Release/client.exe"

clean: clean_engine clean_client

clean_engine: 
	$(MAKE) -C engine clean

clean_client: 
	$(MAKE) -C client clean

.PHONY: all build_engine build_client cross_win clean clean_engine clean_client