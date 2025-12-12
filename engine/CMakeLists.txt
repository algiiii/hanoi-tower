# engine/CMakeLists.txt

# Trova tutti i file .cpp e .h nella cartella engine
file(GLOB_RECURSE ENGINE_SOURCES "*.cpp")
file(GLOB_RECURSE ENGINE_HEADERS "*.h")

# Crea una libreria CONDIVISA (DLL) chiamata "engine"
add_library(engine SHARED ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# Definisce ENGINE_EXPORTS solo quando si compila la libreria (per la dllexport)
target_compile_definitions(engine PRIVATE ENGINE_EXPORTS)
# Definisce _WINDOWS e _DEBUG se necessario (CMake gestisce DEBUG automaticamente in base alla build)
if(WIN32)
    target_compile_definitions(engine PRIVATE _WINDOWS)
endif()

# INCLUDE DIRECTORIES: Dove trovare gli header (GLM, FreeImage, FreeGLUT)
# NOTA: Aggiusta i percorsi "dependencies/..." se le cartelle interne hanno nomi diversi
target_include_directories(engine PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/dependencies/glm
    ${CMAKE_SOURCE_DIR}/dependencies/freeglut/include
    ${CMAKE_SOURCE_DIR}/dependencies/freeimage/Dist
)

# LINK LIBRARIES: Dove trovare i file .lib
# Qui devi puntare ai file .lib dentro dependencies. Esempio generico:
target_link_directories(engine PRIVATE
    ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib
    ${CMAKE_SOURCE_DIR}/dependencies/freeimage/Dist
)

# Collega le librerie necessarie
target_link_libraries(engine PRIVATE 
    opengl32 
    freeglut    # Assicurati che il file si chiami freeglut.lib
    FreeImage   # Assicurati che il file si chiami FreeImage.lib
)