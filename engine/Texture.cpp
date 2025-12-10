#include "engine.h"
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <iostream>

Eng::Texture::Texture(std::string name) : Object(name)
{
    this->textureId = 0;
}

Eng::Texture::~Texture() {
    if (this->textureId != 0) {
        glDeleteTextures(1, &textureId);
        this->textureId = 0;
    }
}

void Eng::Texture::loadFromFile(std::string path)
{
    // Init FreeImage
    FreeImage_Initialise();

    // 1. Carica l'immagine dal disco
    FREE_IMAGE_FORMAT format = FreeImage_GetFileType(path.c_str(), 0);
    if (format == FIF_UNKNOWN) {
        std::cout << "ERROR: Unknown format for texture: " << path << std::endl;
        return;
    }

    FIBITMAP* bitmap = FreeImage_Load(format, path.c_str());
    if (!bitmap) {
        std::cout << "ERROR: Failed to load texture: " << path << std::endl;
        return;
    }

    // 2. Converti in 32 bit (per sicurezza, così abbiamo RGBA)
    FIBITMAP* bitmap32 = FreeImage_ConvertTo32Bits(bitmap);
    FreeImage_Unload(bitmap); // Liberiamo l'originale

    FreeImage_FlipVertical(bitmap32);

    int width = FreeImage_GetWidth(bitmap32);
    int height = FreeImage_GetHeight(bitmap32);
    void* data = FreeImage_GetBits(bitmap32);

    // 3. Genera e Binda la texture (FONDAMENTALE farlo prima di caricare i dati)
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    // 4. Imposta i parametri di rendering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // IMPORTANTE: Usa MIPMAP_LINEAR per sfruttare le mipmap generate sotto
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    // 5. Carica i dati e genera le Mipmaps
    // Nota: gluBuild2DMipmaps gestisce internamente il ridimensionamento se necessario
    // e carica tutti i livelli della texture.
    // Usiamo width e height corretti, non 256x256!
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, width, height, GL_BGRA_EXT, GL_UNSIGNED_BYTE, data);

    // Pulizia
    FreeImage_Unload(bitmap32);
}

void Eng::Texture::render(const glm::mat4& matrix) const
{
    if (this->textureId > 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, this->textureId);

        glColor3f(1.0f, 1.0f, 1.0f);
    }
}