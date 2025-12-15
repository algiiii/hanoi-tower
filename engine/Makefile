CXX = g++
AR = ar
LD = g++
WINDRES = windres

# --- Separiamo il main di test dai sorgenti della libreria ---
TEST_SRC = main.cpp
# Prende tutti i .cpp tranne il main.cpp
SRCS = $(filter-out $(TEST_SRC), $(wildcard *.cpp))

OBJDIR_DEBUG   = obj/Debug
OBJ_DEBUG      = $(SRCS:%.cpp=$(OBJDIR_DEBUG)/%.o)

OBJDIR_RELEASE = obj/Release
OBJ_RELEASE    = $(SRCS:%.cpp=$(OBJDIR_RELEASE)/%.o)

# Librerie di default (Linux), sovrascrivibili da riga di comando
LIBS_LINUX = -lGL -lGLU -lglut -lfreeimage

# Flag base
INC =
# Aggiungiamo $(EXTRA_FLAGS) per permettere iniezioni esterne (es. -D_WINDOWS)
CFLAGS  = -Wall -std=c++20 -fPIC -m64 -fexceptions $(EXTRA_FLAGS)
LDFLAGS = -m64

# --- DEBUG ---
INC_DEBUG     = $(INC)
CFLAGS_DEBUG  = $(CFLAGS) -g -D_DEBUG
LIBDIR_DEBUG  =
LIB_DEBUG     = $(LIBS_LINUX)
LDFLAGS_DEBUG = $(LDFLAGS)

# Se stiamo compilando una DLL Windows (rilevato dall'estensione)
ifeq ($(findstring .dll,$(OUT_DEBUG)),.dll)
	LDFLAGS_DEBUG += -shared -Wl,--out-implib,bin/Debug/libengine.a
else
	LDFLAGS_DEBUG += -shared
endif
OUT_DEBUG = bin/Debug/libengine.so

# --- RELEASE ---
INC_RELEASE     = $(INC)
CFLAGS_RELEASE  = $(CFLAGS) -O2
LIBDIR_RELEASE  =
LIB_RELEASE     = $(LIBS_LINUX)
LDFLAGS_RELEASE = $(LDFLAGS) -s

ifeq ($(findstring .dll,$(OUT_RELEASE)),.dll)
	LDFLAGS_RELEASE += -shared -Wl,--out-implib,bin/Release/libengine.a
else
	LDFLAGS_RELEASE += -shared
endif
OUT_RELEASE = bin/Release/libengine.so

all: debug release

clean: clean_debug clean_release clean_test

# --- TARGETS ---
before_debug:
	test -d bin/Debug || mkdir -p bin/Debug
	test -d $(OBJDIR_DEBUG) || mkdir -p $(OBJDIR_DEBUG)

debug: before_debug $(OBJ_DEBUG)
	$(CXX) $(LDFLAGS_DEBUG) $(LIBDIR_DEBUG) -o $(OUT_DEBUG) $(OBJ_DEBUG) $(LIB_DEBUG)

$(OBJDIR_DEBUG)/%.o: %.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC_DEBUG) -c $< -o $@

clean_debug:
	rm -f $(OBJ_DEBUG) $(OUT_DEBUG) bin/Debug/libengine.a
	rm -rf bin/Debug
	rm -rf $(OBJDIR_DEBUG)

before_release:
	test -d bin/Release || mkdir -p bin/Release
	test -d $(OBJDIR_RELEASE) || mkdir -p $(OBJDIR_RELEASE)

release: before_release $(OBJ_RELEASE)
	$(CXX) $(LDFLAGS_RELEASE) $(LIBDIR_RELEASE) -o $(OUT_RELEASE) $(OBJ_RELEASE) $(LIB_RELEASE)

$(OBJDIR_RELEASE)/%.o: %.cpp
	$(CXX) $(CFLAGS_RELEASE) $(INC_RELEASE) -c $< -o $@

clean_release:
	rm -f $(OBJ_RELEASE) $(OUT_RELEASE) bin/Release/libengine.a
	rm -rf bin/Release
	rm -rf $(OBJDIR_RELEASE)

# --- Target TEST ---
# 1. Dipende da 'release' (per assicurarsi che la libengine esista)
# 2. Compila test_runner linkando bin/Release e -lengine
# 3. Esegue test_runner settando LD_LIBRARY_PATH
test: release
	@echo "--- COMPILAZIONE TEST ---"
	$(CXX) $(CFLAGS_RELEASE) $(TEST_SRC) -o test_runner -Lbin/Release -lengine $(LIBS_LINUX)
	@echo "--- ESECUZIONE TEST ---"
	export LD_LIBRARY_PATH=bin/Release:$$LD_LIBRARY_PATH && ./test_runner

clean_test:
	rm -f test_runner

.PHONY: before_debug clean_debug before_release clean_release test clean_test