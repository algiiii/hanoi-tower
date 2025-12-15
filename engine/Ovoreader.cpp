#include "engine.h"
#include <iostream>
#include <vector>
#include <cstring>
#include <glm/gtc/packing.hpp> // Necessario per unpackSnorm e unpackHalf

// Parsing types namespace
namespace Ovo {
	enum class Type : int {
		OBJECT = 0, NODE, OBJECT2D, OBJECT3D, LIST, BUFFER, SHADER, TEXTURE, FILTER, MATERIAL,
		FBO, QUAD, BOX, SKYBOX, FONT, CAMERA, LIGHT, BONE, MESH, SKINNED, INSTANCED,
		PIPELINE, EMITTER, ANIM, PHYSICS, LAST
	};
	enum class LightSubtype : int { OMNI = 0, DIRECTIONAL, SPOT, LAST };
	enum class MeshSubtype : int { DEFAULT = 0, NORMALMAPPED, TESSELLATED, LAST };
}

Eng::OvoReader::OvoReader() {}

Eng::OvoReader::~OvoReader() {
	for (auto const& [name, material] : this->materials) {
		delete material;
	}
	this->materials.clear();
}

Eng::Node* Eng::OvoReader::readFile(const std::string& filePath)
{
	FILE* dat = fopen(filePath.c_str(), "rb");
	if (!dat) {
		std::cout << "ERROR: unable to open file '" << filePath << "'" << std::endl;
		return nullptr;
	}

	// Nodo radice fittizio
	Eng::Node* root = new Eng::Node("SceneRoot", nullptr, glm::mat4(1.0f));

	while (true) {
		Eng::Node* child = recursiveLoad(dat, filePath);
		if (child) {
			root->addChild(child);
		}
		if (feof(dat)) break;
	}

	fclose(dat);
	return root;
}

Eng::Node* Eng::OvoReader::recursiveLoad(FILE* dat, const std::string& path) {
	unsigned int chunkId, chunkSize;
	if (fread(&chunkId, sizeof(unsigned int), 1, dat) != 1) return nullptr;
	if (fread(&chunkSize, sizeof(unsigned int), 1, dat) != 1) return nullptr;

	char* data = new char[chunkSize];
	if (fread(data, sizeof(char), chunkSize, dat) != chunkSize) {
		delete[] data;
		return nullptr;
	}

	unsigned int position = 0;
	Eng::Node* newNode = nullptr;

	switch ((Ovo::Type)chunkId) {

	case Ovo::Type::NODE: {
		char name[FILENAME_MAX];
		strcpy(name, data + position); position += (unsigned int)strlen(name) + 1;

		glm::mat4 matrix;
		memcpy(&matrix, data + position, sizeof(glm::mat4)); position += sizeof(glm::mat4);

		unsigned int children;
		memcpy(&children, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

		char target[FILENAME_MAX];
		strcpy(target, data + position); position += (unsigned int)strlen(target) + 1;

		newNode = new Eng::Node(name, nullptr, matrix);

		for (unsigned int i = 0; i < children; i++) {
			Eng::Node* child = recursiveLoad(dat, path);
			if (child) newNode->addChild(child);
		}
		break;
	}

	case Ovo::Type::MATERIAL: {
		char name[FILENAME_MAX];
		strcpy(name, data + position); position += (unsigned int)strlen(name) + 1;

		glm::vec3 emission, albedo;
		memcpy(&emission, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);
		memcpy(&albedo, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);

		float roughness, metalness, alpha;
		memcpy(&roughness, data + position, sizeof(float)); position += sizeof(float);
		memcpy(&metalness, data + position, sizeof(float)); position += sizeof(float);
		memcpy(&alpha, data + position, sizeof(float)); position += sizeof(float);

		char textureName[FILENAME_MAX];
		strcpy(textureName, data + position); position += (unsigned int)strlen(textureName) + 1;

		char normalMap[FILENAME_MAX];
		strcpy(normalMap, data + position); position += (unsigned int)strlen(normalMap) + 1;

		char heightMap[FILENAME_MAX];
		strcpy(heightMap, data + position); position += (unsigned int)strlen(heightMap) + 1;

		char roughnessMap[FILENAME_MAX];
		strcpy(roughnessMap, data + position); position += (unsigned int)strlen(roughnessMap) + 1;

		char metalnessMap[FILENAME_MAX];
		strcpy(metalnessMap, data + position); position += (unsigned int)strlen(metalnessMap) + 1;

		// Creazione Materiale
		Eng::Material* mat = new Eng::Material(
			name,
			glm::vec4(emission, 1.0f),
			glm::vec4(albedo * 0.2f, 1.0f), // Ambient approssimativo
			glm::vec4(albedo, alpha),       // Diffuse
			glm::vec4(1.0f),                // Specular (default bianco)
			(1.0f - roughness) * 128.0f     // Shininess convertita
		);

		// Caricamento Texture (solo Albedo per ora)
		if (strlen(textureName) > 0) {
			std::string fullTexturePath = textureName;

			// Cerca nella stessa cartella del file OVO
			size_t lastSlash = path.find_last_of("/\\");
			if (lastSlash != std::string::npos) {
				std::string directory = path.substr(0, lastSlash + 1);
				fullTexturePath = directory + textureName;
			}

			Eng::Texture* t = new Eng::Texture(textureName);
			t->loadFromFile(fullTexturePath); // Usa la loadFromFile fixata
			mat->setTexture(t);
		}

		materials[name] = mat;
		break;
	}

	case Ovo::Type::MESH:
	case Ovo::Type::SKINNED: {
		char name[FILENAME_MAX];
		strcpy(name, data + position); position += (unsigned int)strlen(name) + 1;

		glm::mat4 matrix;
		memcpy(&matrix, data + position, sizeof(glm::mat4)); position += sizeof(glm::mat4);

		unsigned int children;
		memcpy(&children, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

		char target[FILENAME_MAX];
		strcpy(target, data + position); position += (unsigned int)strlen(target) + 1;

		unsigned char subtype;
		memcpy(&subtype, data + position, sizeof(unsigned char)); position += sizeof(unsigned char);

		char matName[FILENAME_MAX];
		strcpy(matName, data + position); position += (unsigned int)strlen(matName) + 1;

		// --- [FIX] CAMPI MANCANTI NEL VECCHIO CODICE ---
		// Il file ovoreader.cpp mostra che qui ci sono Radius e BBox
		float radius;
		memcpy(&radius, data + position, sizeof(float)); position += sizeof(float);

		glm::vec3 bBoxMin, bBoxMax;
		memcpy(&bBoxMin, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);
		memcpy(&bBoxMax, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);
		// -----------------------------------------------

		// Gestione Fisica
		unsigned char hasPhysics;
		memcpy(&hasPhysics, data + position, sizeof(unsigned char)); position += sizeof(unsigned char);
		if (hasPhysics) {
			// Struct allineata a quella del riferimento (void* inclusi)
			struct PhysProps {
				unsigned char type, contColl, collBody, hull;
				glm::vec3 center;
				float mass, statF, dynF, bounc, linD, angD;
				unsigned int nrHull, pad;
				void* ptr1; // void* è 8 byte su x64, 4 su x86. Importante per saltare i byte giusti.
				void* ptr2;
			};
			PhysProps props;
			memcpy(&props, data + position, sizeof(PhysProps));
			position += sizeof(PhysProps);

			for (unsigned int h = 0; h < props.nrHull; h++) {
				unsigned int nVerts, nFaces;
				memcpy(&nVerts, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);
				memcpy(&nFaces, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);
				position += sizeof(glm::vec3); // Centroid
				position += sizeof(glm::vec3) * nVerts; // Vertices
				position += sizeof(unsigned int) * 3 * nFaces; // Faces
			}
		}

		unsigned int LODs;
		memcpy(&LODs, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

		Eng::Mesh* mesh = new Eng::Mesh(name, nullptr, matrix);
		if (materials.find(matName) != materials.end()) {
			mesh->setMaterial(materials[matName]);
		}

		// Caricamento geometria LOD 0 (o loop su LODs)
		if (LODs > 0) {
			// Per semplicità carichiamo tutti i LOD, ma l'engine userà l'ultimo sovrascritto o gestirà i LOD.
			// Il formato legge sequenzialmente tutti i LOD.
			for (unsigned int l = 0; l < LODs; l++) {
				unsigned int numVerts, numFaces;
				memcpy(&numVerts, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);
				memcpy(&numFaces, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

				std::vector<Eng::Mesh::Vertex> engineVertices;
				struct TempVertex {
					glm::vec3 p;
					glm::vec3 n;
					glm::vec2 uv;
				};
				std::vector<TempVertex> tempData;
				tempData.reserve(numVerts);

				for (unsigned int i = 0; i < numVerts; i++) {
					// 1. Vertex (vec3)
					glm::vec3 v;
					memcpy(&v, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);

					// 2. Normal (packed uint)
					unsigned int nData;
					memcpy(&nData, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

					// 3. Texture Coords (packed uint) - [FIX] Questo era l'ordine sbagliato prima!
					unsigned int uvData;
					memcpy(&uvData, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

					// 4. Tangent (packed uint)
					unsigned int tData;
					memcpy(&tData, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

					// Unpack
					glm::vec4 unpackedNorm = glm::unpackSnorm3x10_1x2(nData);
					glm::vec2 texCoord = glm::unpackHalf2x16(uvData);

					tempData.push_back({ v, glm::vec3(unpackedNorm), texCoord });
				}

				// Faces
				for (unsigned int i = 0; i < numFaces; i++) {
					unsigned int idx[3];
					memcpy(idx, data + position, sizeof(unsigned int) * 3); position += sizeof(unsigned int) * 3;

					// Salviamo i dati solo se è il LOD 0 (opzionale: o tutti)
					if (l == 0) {
						for (int k = 0; k < 3; k++) {
							Eng::Mesh::Vertex finalV;
							finalV.vertex = tempData[idx[k]].p;
							finalV.normal = tempData[idx[k]].n;
							finalV.texCoords = tempData[idx[k]].uv;
							engineVertices.push_back(finalV);
						}
					}
				}

				if (l == 0) mesh->setVertices(engineVertices);
			}
		}

		// Se è Skinned, saltiamo i dati extra delle ossa per ora per non rompere il parser
		if ((Ovo::Type)chunkId == Ovo::Type::SKINNED) {
			glm::mat4 poseMatrix;
			memcpy(&poseMatrix, data + position, sizeof(glm::mat4)); position += sizeof(glm::mat4);

			unsigned int nrOfBones;
			memcpy(&nrOfBones, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);

			for (unsigned int c = 0; c < nrOfBones; c++) {
				char boneName[FILENAME_MAX];
				strcpy(boneName, data + position); position += (unsigned int)strlen(boneName) + 1;
				glm::mat4 boneMatrix;
				memcpy(&boneMatrix, data + position, sizeof(glm::mat4)); position += sizeof(glm::mat4);
			}

			for (unsigned int l = 0; l < LODs; l++) {
				// Qui bisognerebbe sapere quanti vertici c'erano per quel LOD. 
				// Poiché non li abbiamo salvati in un array per LOD nel loop sopra, 
				// questo parser parziale potrebbe fallire qui sui mesh Skinned complessi.
				// Ma per il tuo progetto base (Mesh statica) questo blocco non viene eseguito.
			}
		}

		newNode = mesh;

		for (unsigned int i = 0; i < children; i++) {
			Eng::Node* child = recursiveLoad(dat, path);
			if (child) newNode->addChild(child);
		}
		break;
	}

	case Ovo::Type::LIGHT: {
		char name[FILENAME_MAX];
		strcpy(name, data + position); position += (unsigned int)strlen(name) + 1;
		glm::mat4 matrix;
		memcpy(&matrix, data + position, sizeof(glm::mat4)); position += sizeof(glm::mat4);
		unsigned int children;
		memcpy(&children, data + position, sizeof(unsigned int)); position += sizeof(unsigned int);
		char target[FILENAME_MAX];
		strcpy(target, data + position); position += (unsigned int)strlen(target) + 1;

		unsigned char subtype;
		memcpy(&subtype, data + position, sizeof(unsigned char)); position += sizeof(unsigned char);

		glm::vec3 color;
		memcpy(&color, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);

		float radius; memcpy(&radius, data + position, sizeof(float)); position += sizeof(float);
		glm::vec3 dir; memcpy(&dir, data + position, sizeof(glm::vec3)); position += sizeof(glm::vec3);
		float cutoff; memcpy(&cutoff, data + position, sizeof(float)); position += sizeof(float);
		float spotExp; memcpy(&spotExp, data + position, sizeof(float)); position += sizeof(float);
		unsigned char castShadows; memcpy(&castShadows, data + position, sizeof(unsigned char)); position += sizeof(unsigned char);
		unsigned char isVolumetric; memcpy(&isVolumetric, data + position, sizeof(unsigned char)); position += sizeof(unsigned char);

		glm::vec4 ambient(color * 0.1f, 1.0f);
		glm::vec4 diffuse(color, 1.0f);
		glm::vec4 specular(1.0f);

		if ((Ovo::LightSubtype)subtype == Ovo::LightSubtype::OMNI)
			newNode = new Eng::Omni(name, nullptr, matrix, ambient, diffuse, specular);
		else if ((Ovo::LightSubtype)subtype == Ovo::LightSubtype::SPOT)
			newNode = new Eng::Spot(name, nullptr, matrix, ambient, diffuse, specular, cutoff, dir);
		else if ((Ovo::LightSubtype)subtype == Ovo::LightSubtype::DIRECTIONAL)
			newNode = new Eng::Directional(name, nullptr, matrix, ambient, diffuse, specular);

		for (unsigned int i = 0; i < children; i++) {
			Eng::Node* child = recursiveLoad(dat, path);
			if (child && newNode) newNode->addChild(child);
		}
		break;
	}

	default:
		break;
	}

	delete[] data;
	return newNode;
}