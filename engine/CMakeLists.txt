# engine/CMakeLists.txt

file(GLOB_RECURSE ENGINE_SOURCES "*.cpp")
file(GLOB_RECURSE ENGINE_HEADERS "*.h")

add_library(engine SHARED ${ENGINE_SOURCES} ${ENGINE_HEADERS})

target_compile_definitions(engine PRIVATE ENGINE_EXPORTS)

# ==========================================
#  SELEZIONE LIBRERIE IN BASE AL SISTEMA
# ==========================================

if(WIN32)
    # --- WINDOWS ---
    target_compile_definitions(engine PRIVATE FREEGLUT_STATIC FREEIMAGE_LIB _WINDOWS)

    target_include_directories(engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/dependencies/glm/include
        ${CMAKE_SOURCE_DIR}/dependencies/freeglut/include
        ${CMAKE_SOURCE_DIR}/dependencies/freeimage/include
    )

    if(MSVC)
        target_link_libraries(engine PRIVATE
            opengl32
            debug     ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib/x64/Debug/freeglut_staticd.lib
            optimized ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib/x64/Release/freeglut_static.lib
            debug     ${CMAKE_SOURCE_DIR}/dependencies/freeimage/lib/x64/Debug/FreeImage.lib
            optimized ${CMAKE_SOURCE_DIR}/dependencies/freeimage/lib/x64/Release/FreeImage.lib
        )
    else()
        target_link_libraries(engine PRIVATE
            opengl32 glu32
            ${CMAKE_SOURCE_DIR}/dependencies/freeglut/lib/mingw/libfreeglut.a
            ${CMAKE_SOURCE_DIR}/dependencies/freeimage/lib/mingw/libFreeImage.a
        )
    endif()

else()
    # --- LINUX ---

    target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

    find_package(OpenGL REQUIRED)
    find_package(GLUT REQUIRED)
    find_package(PkgConfig REQUIRED)

    pkg_check_modules(FREEIMAGE REQUIRED freeimage)

    target_include_directories(engine PRIVATE ${FREEIMAGE_INCLUDE_DIRS})

    target_link_libraries(engine PRIVATE
        OpenGL::GL
        OpenGL::GLU
        GLUT::GLUT
        ${FREEIMAGE_LIBRARIES}
    )

    target_compile_options(engine PRIVATE -fPIC)
endif()
