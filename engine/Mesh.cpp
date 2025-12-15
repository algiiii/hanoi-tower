

// --- BLOCCO CRITICO PER FIXARE GLI ERRORI WINDOWS ---
#define WIN32_LEAN_AND_MEAN  // Esclude API Windows rare (come quelle che definiscono 'byte' in rpcndr.h)
#define NOMINMAX             // Evita conflitti con std::min e std::max
#include <GL/freeglut.h>     // Ora puoi includerlo in sicurezza
// ---------------------------------------------------

//dopo per far caricare prima la parte sopra
#include "engine.h"

bool Eng::Mesh::shadowRenderMode = false;

void Eng::Mesh::setMaterial(Eng::Material* material) {

	 this->material = material;
}

Eng::Material* Eng::Mesh::getMaterial()
{
	 return this->material;
}



Eng::Mesh::Mesh(std::string name, Node* parent, glm::mat4 matrix) :Node(name, parent, matrix)
{
}; 

void Eng::Mesh::setVertices(std::vector<Vertex> vertices) {
	this->vertices = vertices;
}

float Eng::Mesh::getMaximumHeight() const {
	//initializing at minimum
	float max = -FLT_MIN;

	for (Vertex v : vertices) {
		if (v.vertex.y > max) {
			max = v.vertex.y;
		}
	}
	return max;
}


void Eng::Mesh::render(const glm::mat4& C) const {
	Node::render(C);
	if (shadowRenderMode) {
		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		glColor3f(0.0f, 0.0f, 0.0f);
	}
	else {
		// Comportamento standard
		if (this->material) {
			this->material->render(C);
		}
	}

	glBegin(GL_TRIANGLES);

	for (const auto& v : this->vertices)
	{
		//glColor3f(1.0f, 1.0f, 1.0f);
		glNormal3f(v.normal.x, v.normal.y, v.normal.z);

		glTexCoord2f(v.texCoords.x, v.texCoords.y);
		glVertex3f(v.vertex.x, v.vertex.y, v.vertex.z);
	}

	if (shadowRenderMode) {
		glColor3f(1.0f, 1.0f, 1.0f);
	}

	glEnd();
}
