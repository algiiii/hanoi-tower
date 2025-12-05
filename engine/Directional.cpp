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
    // Nota: NON chiamiamo Light::render() per evitare di settare la posizione due volte in modo errato.
    // Facciamo tutto qui o refactorizziamo Light per essere più flessibile.

    unsigned int nr = getLightEnum(getLightNumber());
    glEnable(nr);

    // CALCOLO DIREZIONE DALLA MATRICE
    // Prendiamo un vettore che punta in basso (0,-1,0) e lo trasformiamo con la matrice mondo
    glm::vec4 direction = worldMatrix * glm::vec4(0.0f, -1.0f, 0.0f, 0.0f); // W=0 per direzionale

    float pos[] = { direction.x, direction.y, direction.z, 0.0f };
    glLightfv(nr, GL_POSITION, pos);
}

void Eng::Directional::setDirection(glm::vec3 direction) {
	Light::setPosition(direction);
}
