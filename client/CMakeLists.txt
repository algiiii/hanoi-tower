# client/CMakeLists.txt

# Trova i sorgenti del client
file(GLOB CLIENT_SOURCES "*.cpp")

# Crea l'eseguibile
add_executable(client ${CLIENT_SOURCES})

# Collega l'eseguibile alla libreria engine
# CMake gestirà automaticamente i percorsi degli include definiti come PUBLIC nell'engine
target_link_libraries(client engine)

# (Opzionale) Copia le DLL (engine.dll, freeglut.dll, ecc) nella cartella dell'exe dopo la build
add_custom_command(TARGET client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:engine>
    $<TARGET_FILE_DIR:client>
)