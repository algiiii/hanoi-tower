file(GLOB CLIENT_SOURCES "*.cpp")

add_executable(client ${CLIENT_SOURCES})

target_link_libraries(client engine)

# essential to load models
set_property(TARGET client PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "$(OutDir)")

# --- COPIA AUTOMATICA ASSET E DLL ---
# Questo comando viene eseguito DOPO la compilazione (POST_BUILD)
add_custom_command(TARGET client POST_BUILD
    # 1. Copia engine.dll
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:engine>
        $<TARGET_FILE_DIR:client>

    # 3. Copia l'intera cartella 'model'
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/model
        $<TARGET_FILE_DIR:client>/model
        
    COMMENT "Copia di DLL e Asset nella cartella di output..."
)