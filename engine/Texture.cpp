#include "engine.h"
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <iostream>

Eng::Texture::Texture(std::string name) : Object(name)
{
    this->textureId = 0;
}

void Eng::Texture::loadFromFile(std::string path)
{
    // Init/free FreeImage (only required when used a static lib):
    FreeImage_Initialise(); // Call this when you initialize your engine
    // Load an image from file:
    FIBITMAP* bitmap = FreeImage_Load(FreeImage_GetFileType(path.c_str(), 0),path.c_str());
    // Load image into OpenGL:
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
        FreeImage_GetWidth(bitmap), FreeImage_GetHeight(bitmap),
        0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, // FreeImage uses BGR
        (void*)FreeImage_GetBits(bitmap));

    // Create and bind a texture:
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    // Change texture settings:
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    // Load texture content from a byte array:
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB,
        GL_UNSIGNED_BYTE, bitmap);
}

void Eng::Texture::render(const glm::mat4& matrix) const
{
    // ATTENZIONE: Qui non devi MAI chiamare glGenTextures o glTexImage2D!
    // Qui devi solo dire "Attiva la texture numero X".

    if (this->textureId > 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, this->textureId);

        // Assicurati che il colore sia bianco per non alterare la texture
        glColor3f(1.0f, 1.0f, 1.0f);
    }
}