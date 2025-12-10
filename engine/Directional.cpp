#include "engine.h"
#include <GL/freeglut.h>

// Costruttore: Passiamo una matrice, non una direzione vettoriale!
Eng::Directional::Directional(std::string name, Node* parent, glm::mat4 matrix, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular)
    : Light(name, parent, matrix, ambient, diffuse, specular)
{
    // Non serve settare direction o W qui. 
    // La direzione è implicita nella matrice 'matrix'.
}

Eng::Directional::~Directional() {}

void Eng::Directional::render(const glm::mat4& worldMatrix) const {

    Light::render(worldMatrix);

    unsigned int nr = getLightEnum(getLightNumber());
    glEnable(nr);

    // 1. Carica la matrice del nodo (che include già la View della camera + la trasformazione dell'oggetto)
    glLoadMatrixf(glm::value_ptr(worldMatrix));

    // 2. Definisci la direzione LOCALE della luce (es. punta verso il basso, o lungo -Z)
    // W = 0 indica che è una luce Direzionale (vettore infinito)
    // Nota: Se vuoi che la luce segua la rotazione del nodo "Sole", usa la direzione locale standard.
    // Solitamente si usa (0, 0, 1, 0) o (0, -1, 0, 0) come "fronte" di default.
    float localDirection[] = { 0.0f, -1.0f, 0.0f, 0.0f };

    // 3. OpenGL moltiplicherà localDirection * worldMatrix automaticamente
    glLightfv(nr, GL_POSITION, localDirection);

}
