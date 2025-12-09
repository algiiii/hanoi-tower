CXX = g++
AR = ar
LD = g++
WINDRES = windres

# 1. Trova AUTOMATICAMENTE tutti i file .cpp nella cartella engine
SRCS = $(wildcard *.cpp)

# Crea la lista degli oggetti corrispondenti (.o)
OBJDIR_DEBUG = obj/Debug
OBJ_DEBUG = $(SRCS:%.cpp=$(OBJDIR_DEBUG)/%.o)

OBJDIR_RELEASE = obj/Release
OBJ_RELEASE = $(SRCS:%.cpp=$(OBJDIR_RELEASE)/%.o)

# 2. Flag fondamentali per Linux (OpenGL, GLU, FreeGLUT)
LIBS_LINUX = -lGL -lGLU -lglut

INC = 
CFLAGS = -Wall -std=c++20 -fPIC -m64 -fexceptions
RCFLAGS = 
RESINC = 
LIBDIR = 
LIB = 
LDFLAGS = -m64

# Configurazione DEBUG
INC_DEBUG = $(INC)
CFLAGS_DEBUG = $(CFLAGS) -g -D_DEBUG
RESINC_DEBUG = $(RESINC)
RCFLAGS_DEBUG = $(RCFLAGS)
LIBDIR_DEBUG = $(LIBDIR)
# Aggiungiamo LIBS_LINUX qui sotto
LIB_DEBUG = $(LIB) $(LIBS_LINUX)
LDFLAGS_DEBUG = $(LDFLAGS)
DEP_DEBUG = 
OUT_DEBUG = bin/Debug/libengine.so

# Configurazione RELEASE
INC_RELEASE = $(INC)
CFLAGS_RELEASE = $(CFLAGS) -O2
RESINC_RELEASE = $(RESINC)
RCFLAGS_RELEASE = $(RCFLAGS)
LIBDIR_RELEASE = $(LIBDIR)
# Aggiungiamo LIBS_LINUX qui sotto
LIB_RELEASE = $(LIB) $(LIBS_LINUX)
LDFLAGS_RELEASE = $(LDFLAGS) -s
DEP_RELEASE = 
OUT_RELEASE = bin/Release/libengine.so

all: debug release

clean: clean_debug clean_release

# --- TARGET DEBUG ---
before_debug: 
	test -d bin/Debug || mkdir -p bin/Debug
	test -d $(OBJDIR_DEBUG) || mkdir -p $(OBJDIR_DEBUG)

debug: before_debug out_debug

# Regola generica per compilare qualsiasi .cpp in .o
out_debug: $(OBJ_DEBUG)
	$(LD) -shared $(LIBDIR_DEBUG) $(OBJ_DEBUG) -o $(OUT_DEBUG) $(LDFLAGS_DEBUG) $(LIB_DEBUG)

$(OBJDIR_DEBUG)/%.o: %.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC_DEBUG) -c $< -o $@

clean_debug: 
	rm -f $(OBJ_DEBUG) $(OUT_DEBUG)
	rm -rf bin/Debug
	rm -rf $(OBJDIR_DEBUG)

# --- TARGET RELEASE ---
before_release: 
	test -d bin/Release || mkdir -p bin/Release
	test -d $(OBJDIR_RELEASE) || mkdir -p $(OBJDIR_RELEASE)

release: before_release out_release

out_release: $(OBJ_RELEASE)
	$(LD) -shared $(LIBDIR_RELEASE) $(OBJ_RELEASE) -o $(OUT_RELEASE) $(LDFLAGS_RELEASE) $(LIB_RELEASE)

$(OBJDIR_RELEASE)/%.o: %.cpp
	$(CXX) $(CFLAGS_RELEASE) $(INC_RELEASE) -c $< -o $@

clean_release: 
	rm -f $(OBJ_RELEASE) $(OUT_RELEASE)
	rm -rf bin/Release
	rm -rf $(OBJDIR_RELEASE)

.PHONY: before_debug after_debug clean_debug before_release after_release clean_release