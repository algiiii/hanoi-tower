# ==========================================
# CONFIGURAZIONE COMPILATORI
# ==========================================
CXX_LINUX = g++
CXX_WIN   = x86_64-w64-mingw32-g++

# ==========================================
# SORGENTI (Adatta i percorsi se necessario)
# ==========================================
# Cerca i file .cpp sia nella root delle cartelle che in eventuali sottocartelle src
SRC_ENGINE = $(wildcard engine/*.cpp engine/src/*.cpp)
SRC_CLIENT = $(wildcard client/*.cpp client/src/*.cpp)

# ==========================================
# PERCORSI DI OUTPUT (Come richiesto dal CI)
# ==========================================
DIR_OUT_LINUX_ENG = engine/bin/Release
DIR_OUT_LINUX_CLI = client/bin/Release
DIR_OUT_WIN_ENG   = engine/bin/Release
DIR_OUT_WIN_CLI   = client/bin/Release

OUT_LINUX_ENGINE = $(DIR_OUT_LINUX_ENG)/libengine.so
OUT_LINUX_CLIENT = $(DIR_OUT_LINUX_CLI)/client
OUT_WIN_ENGINE   = $(DIR_OUT_WIN_ENG)/engine.dll
OUT_WIN_CLIENT   = $(DIR_OUT_WIN_CLI)/client.exe

# ==========================================
# FLAG COMUNI
# ==========================================
# Standard C++20 come nel tuo makefile originale
CXXFLAGS_COMMON = -O2 -Wall -std=c++20 -m64

# --- LINUX FLAGS ---
# -fPIC è obbligatorio per le shared library .so
# -Iengine serve al client per trovare gli header dell'engine
INC_LINUX = -Iengine -Iclient -Imodels
CXXFLAGS_LINUX = $(CXXFLAGS_COMMON) -fPIC $(INC_LINUX)
LIBS_LINUX = -lGL -lGLU -lglut -lfreeimage

# Linker per Client Linux: -Wl,-rpath,'$ORIGIN' permette all'eseguibile di trovare la .so nella stessa cartella
LDFLAGS_CLI_LINUX = -L$(DIR_OUT_LINUX_ENG) -lengine -Wl,-rpath,'$$ORIGIN'

# --- WINDOWS FLAGS (Cross-Compile) ---
# Include paths per le dipendenze scaricate dal CI
INC_WIN = -Iengine -Iclient -Imodels -Idependencies -Idependencies/glm -Idependencies/freeglut/include -Idependencies/freeimage/include
CXXFLAGS_WIN = $(CXXFLAGS_COMMON) -D_WIN32 -D_WINDOWS $(INC_WIN)

# Percorsi librerie Windows
LIBS_WIN_PATHS = -Ldependencies/freeglut/bin/x64 -Ldependencies/freeimage/lib/x64
LIBS_WIN = -lfreeglut -lFreeImage -lopengl32 -lglu32 -lws2_32

# Linker Engine Windows: deve creare anche il file .a di importazione
LDFLAGS_ENG_WIN = -shared $(LIBS_WIN_PATHS) $(LIBS_WIN) -Wl,--out-implib,$(DIR_OUT_WIN_ENG)/libengine.a
# Linker Client Windows
LDFLAGS_CLI_WIN = $(LIBS_WIN_PATHS) -L$(DIR_OUT_WIN_ENG) -lengine $(LIBS_WIN)

# ==========================================
# REGOLE DI BUILD
# ==========================================

.PHONY: all clean cross_win dirs_linux dirs_win

# 1. DEFAULT (Linux): Compila Engine poi Client
all: dirs_linux linux_engine linux_client

# 2. CI WINDOWS (Cross-Compile): Compila Engine poi Client
cross_win: dirs_win win_engine win_client

# --- TARGET LINUX ---
linux_engine: $(SRC_ENGINE)
	@echo "--- Building Engine (Linux) ---"
	$(CXX_LINUX) $(CXXFLAGS_LINUX) -shared -o $(OUT_LINUX_ENGINE) $(SRC_ENGINE) $(LIBS_LINUX)

linux_client: $(SRC_CLIENT)
	@echo "--- Building Client (Linux) ---"
	$(CXX_LINUX) $(CXXFLAGS_LINUX) -o $(OUT_LINUX_CLIENT) $(SRC_CLIENT) $(LDFLAGS_CLI_LINUX)

# --- TARGET WINDOWS ---
win_engine: $(SRC_ENGINE)
	@echo "--- Building Engine (Windows) ---"
	$(CXX_WIN) $(CXXFLAGS_WIN) -shared -o $(OUT_WIN_ENGINE) $(SRC_ENGINE) $(LDFLAGS_ENG_WIN)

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