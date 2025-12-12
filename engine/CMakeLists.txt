# engine/CMakeLists.txt

# Trova tutti i file .cpp e .h nella cartella engine
file(GLOB_RECURSE ENGINE_SOURCES "*.cpp")
file(GLOB_RECURSE ENGINE_HEADERS "*.h")

# Crea la libreria CONDIVISA (DLL)
add_library(engine SHARED ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# Definisce ENGINE_EXPORTS (per la tua DLL)
target_compile_definitions(engine PRIVATE ENGINE_EXPORTS)
if(WIN32)
    target_compile_definitions(engine PRIVATE _WINDOWS)
endif()

# Definisce FREEGLUT_STATIC perché stai usando la versione statica .lib
target_compile_definitions(engine PRIVATE 
    ENGINE_EXPORTS 
    FREEGLUT_STATIC 
    FREEIMAGE_LIB
)

# --- INCLUDE DIRECTORIES ---
target_include_directories(engine PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/dependencies/glm/include
    ${CMAKE_SOURCE_DIR}/dependencies/freeglut/include
    ${CMAKE_SOURCE_DIR}/dependencies/freeimage/include
)

# --- LINK LIBRARIES ---
# Usiamo "debug" e "optimized" (release) per scegliere il file .lib giusto automaticamente
target_link_libraries(engine PRIVATE 
    opengl32
    
    # FreeGLUT (Versione Statica)
    debug     ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib/x64/Debug/freeglut_staticd.lib
    optimized ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib/x64/Release/freeglut_static.lib

    # FreeImage
    debug     ${CMAKE_SOURCE_DIR}/dependencies/freeimage/lib/x64/Debug/FreeImage.lib
    optimized ${CMAKE_SOURCE_DIR}/dependencies/freeimage/lib/x64/Release/FreeImage.lib
)