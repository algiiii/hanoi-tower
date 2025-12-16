# ==========================================
# CONFIGURAZIONE COMPILATORI
# ==========================================
CXX_LINUX = g++
CXX_WIN   = x86_64-w64-mingw32-g++

# ==========================================
# SORGENTI
# ==========================================
SRC_ENGINE_ALL = $(wildcard engine/*.cpp engine/src/*.cpp)
SRC_TEST = engine/test.cpp
SRC_ENGINE = $(filter-out $(SRC_TEST), $(SRC_ENGINE_ALL))
SRC_CLIENT = $(wildcard client/*.cpp client/src/*.cpp)

# ==========================================
# PERCORSI DI OUTPUT
# ==========================================
DIR_OUT_LINUX_ENG = engine/bin/Release
DIR_OUT_LINUX_CLI = client/bin/Release
DIR_OUT_LINUX_TEST = engine/bin/Release
DIR_OUT_WIN_ENG   = engine/bin/Release
DIR_OUT_WIN_CLI   = client/bin/Release

OUT_LINUX_ENGINE = $(DIR_OUT_LINUX_ENG)/libengine.so
OUT_LINUX_CLIENT = $(DIR_OUT_LINUX_CLI)/client
OUT_LINUX_TEST = $(DIR_OUT_LINUX_TEST)/test_runner
OUT_WIN_ENGINE   = $(DIR_OUT_WIN_ENG)/engine.dll
OUT_WIN_CLIENT   = $(DIR_OUT_WIN_CLI)/client.exe

# ==========================================
# FLAG COMUNI
# ==========================================
CXXFLAGS_COMMON = -O2 -Wall -std=c++20 -m64

# --- LINUX FLAGS ---
INC_LINUX = -Iengine -Iclient -Imodels -Idependencies/glm/include
CXXFLAGS_LINUX_LIB = $(CXXFLAGS_COMMON) -fPIC $(INC_LINUX)
CXXFLAGS_LINUX_EXE = $(CXXFLAGS_COMMON) $(INC_LINUX)
LIBS_LINUX = -lGL -lGLU -lglut -lfreeimage

LDFLAGS_CLI_LINUX = -L$(DIR_OUT_LINUX_ENG) -lengine -Wl,-rpath,'$$ORIGIN'

# --- WINDOWS FLAGS ---
INC_WIN = -Iengine -Iclient -Imodels -Idependencies -Idependencies/glm -Idependencies/freeglut/include -Idependencies/freeimage/include
CXXFLAGS_WIN = $(CXXFLAGS_COMMON) -D_WIN32 -D_WINDOWS $(INC_WIN)

# ### CORREZIONE QUI SOTTO: cambiata cartella da 'bin' a 'lib' per freeglut ###
LIBS_WIN_PATHS = -Ldependencies/freeglut/lib/x64 -Ldependencies/freeimage/lib/x64
LIBS_WIN = -lfreeglut -lFreeImage -lopengl32 -lglu32 -lws2_32

# Linker con -static per includere libstdc++ e le altre di sistema
LDFLAGS_ENG_WIN = -static -shared $(LIBS_WIN_PATHS) $(LIBS_WIN) -Wl,--out-implib,$(DIR_OUT_WIN_ENG)/libengine.a
LDFLAGS_CLI_WIN = -static $(LIBS_WIN_PATHS) -L$(DIR_OUT_WIN_ENG) -lengine $(LIBS_WIN)

# ==========================================
# REGOLE DI BUILD
# ==========================================

.PHONY: all clean cross_win dirs_linux dirs_win test

# 1. DEFAULT (Linux)
all: dirs_linux linux_engine linux_client

# 2. CI WINDOWS (Cross-Compile)
cross_win: dirs_win win_engine win_client

# 3. TEST (Linux)
test: dirs_linux
	@echo "--- Running Tests (Linux) ---"
	make linux_test
	./$(OUT_LINUX_TEST)

# --- TARGET LINUX ---
linux_engine: $(SRC_ENGINE)
	@echo "--- Building Engine (Linux) ---"
	$(CXX_LINUX) $(CXXFLAGS_LINUX_LIB) -shared -o $(OUT_LINUX_ENGINE) $(SRC_ENGINE) $(LIBS_LINUX)

linux_client: $(SRC_CLIENT)
	@echo "--- Building Client (Linux) ---"
	$(CXX_LINUX) $(CXXFLAGS_LINUX_EXE) -o $(OUT_LINUX_CLIENT) $(SRC_CLIENT) $(LDFLAGS_CLI_LINUX)

linux_test: $(SRC_ENGINE) $(SRC_TEST)
	@echo "--- Building Tests (Linux) ---"
	$(CXX_LINUX) $(CXXFLAGS_LINUX_EXE) -o $(OUT_LINUX_TEST) $(SRC_ENGINE) $(SRC_TEST) $(LIBS_LINUX)

# --- TARGET WINDOWS ---
win_engine: $(SRC_ENGINE)
	@echo "--- Building Engine (Windows) ---"
	$(CXX_WIN) $(CXXFLAGS_WIN) -DENGINE_EXPORTS -shared -o $(OUT_WIN_ENGINE) $(SRC_ENGINE) $(LDFLAGS_ENG_WIN)

win_client: $(SRC_CLIENT)
	@echo "--- Building Client (Windows) ---"
	$(CXX_WIN) $(CXXFLAGS_WIN) -o $(OUT_WIN_CLIENT) $(SRC_CLIENT) $(LDFLAGS_CLI_WIN)

# --- UTILS ---
dirs_linux:
	mkdir -p $(DIR_OUT_LINUX_ENG)
	mkdir -p $(DIR_OUT_LINUX_CLI)

dirs_win:
	mkdir -p $(DIR_OUT_WIN_ENG)
	mkdir -p $(DIR_OUT_WIN_CLI)

clean:
	rm -rf engine/bin client/bin engine/obj client/obj dist_linux dist_win