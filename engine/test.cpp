#include "engine.h"

/**
 * @file		test.cpp
 * @brief	Unit test tecnici per le funzionalità core dell'engine.
 *			Verifica ID, gerarchia nodi, trasformazioni matriciali e logica luci.
 */

#include <iostream>
#include <cassert>
#include <cmath>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "engine.h"

 // --- Helper per confronti floating point ---
bool areSame(float a, float b, float epsilon = 0.001f) {
    return std::fabs(a - b) < epsilon;
}

// --- Helper per verifica vettori ---
bool areVec3Equal(const glm::vec3& v1, const glm::vec3& v2) {
    return areSame(v1.x, v2.x) && areSame(v1.y, v2.y) && areSame(v1.z, v2.z);
}

// --- TEST 1: Gestione Oggetti e ID univoci ---
void testObject() {
    std::cout << "[TEST] Object & ID Generation..." << std::endl;

    // Creiamo due nodi slegati
    Eng::Node* o1 = new Eng::Node("Obj1", nullptr, glm::mat4(1.0f));
    Eng::Node* o2 = new Eng::Node("Obj2", nullptr, glm::mat4(1.0f));

    // Verifica nomi
    assert(o1->getName() == "Obj1" && "Errore: Nome oggetto non corrisponde");
    assert(o2->getName() == "Obj2" && "Errore: Nome oggetto non corrisponde");

    // Verifica ID univoci (assumiamo siano incrementali)
    unsigned int id1 = o1->getId();
    unsigned int id2 = o2->getId();
    assert(id1 != id2 && "Errore: Gli ID devono essere univoci");
    assert(id2 > id1 && "Errore: L'ID dovrebbe essere incrementale");

    // Verifica Setter
    o1->setName("NewName");
    assert(o1->getName() == "NewName" && "Errore: setName non funziona");

    // Pulizia
    delete o1;
    delete o2;
    std::cout << " -> PASSATO" << std::endl;
}

// --- TEST 2: Gerarchia Parent-Child ---
void testNodeHierarchy() {
    std::cout << "[TEST] Node Hierarchy..." << std::endl;

    Eng::Node* root = new Eng::Node("Root", nullptr, glm::mat4(1.0f));
    Eng::Node* child1 = new Eng::Node("Child1", nullptr, glm::mat4(1.0f));
    Eng::Node* child2 = new Eng::Node("Child2", nullptr, glm::mat4(1.0f));

    // Aggiunta figli
    root->addChild(child1);
    root->addChild(child2);

    // Verifica connessioni
    assert(root->getChildrenSize() == 2 && "Errore: numero figli errato");
    assert(child1->getParent() == root && "Errore: parent errato per Child1");
    assert(child2->getParent() == root && "Errore: parent errato per Child2");

    // Verifica recupero figli
    assert(root->getChildByIndex(0) == child1 && "Errore: getChildByIndex fallito");
    assert(root->getNodeByName("Child2") == child2 && "Errore: getNodeByName fallito");
    assert(root->getChildById(child1->getId()) == child1 && "Errore: getChildById fallito");

    // Verifica rimozione (logica: remove rimuove dalla lista, ma non cancella la memoria se non gestito)
    unsigned int c1Id = child1->getId();
    root->removeChildById(c1Id);

    assert(root->getChildrenSize() == 1 && "Errore: removeChildById non ha rimosso il nodo");
    assert(root->getChildByIndex(0) == child2 && "Errore: ordine figli errato dopo rimozione");

    // Child1 ora è orfano nel test, lo cancelliamo manualmente
    delete child1;

    // Root possiede ancora Child2, cancellando Root si cancella anche Child2
    delete root;
    std::cout << " -> PASSATO" << std::endl;
}

// --- TEST 3: Matrici e Coordinate Globali ---
void testMatrices() {
    std::cout << "[TEST] Matrices & World Coordinates..." << std::endl;

    // Padre traslato di (10, 0, 0)
    glm::mat4 tParent = glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 0.0f, 0.0f));
    Eng::Node* parent = new Eng::Node("Parent", nullptr, tParent);

    // Figlio traslato di (0, 5, 0) rispetto al padre
    glm::mat4 tChild = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 5.0f, 0.0f));
    Eng::Node* child = new Eng::Node("Child", nullptr, tChild); // Nota: costruttore non fa addChild automatico
    parent->addChild(child);

    // Verifica coordinate locali
    // child->getMatrix() dovrebbe essere solo la traslazione (0,5,0)
    glm::vec4 localOrigin(0, 0, 0, 1);
    glm::vec4 localPos = child->getMatrix() * localOrigin;
    assert(areSame(localPos.x, 0.0f) && areSame(localPos.y, 5.0f));

    // Verifica coordinate globali (World Coordinates)
    // Dovrebbe essere (10, 0, 0) + (0, 5, 0) = (10, 5, 0)
    glm::mat4 worldMat = child->getWorldCoordinates();
    glm::vec4 worldPos = worldMat * localOrigin;

    assert(areSame(worldPos.x, 10.0f) && "Errore WorldCoord X");
    assert(areSame(worldPos.y, 5.0f) && "Errore WorldCoord Y");
    assert(areSame(worldPos.z, 0.0f) && "Errore WorldCoord Z");

    delete parent; // Cancella ricorsivamente anche child
    std::cout << " -> PASSATO" << std::endl;
}

// --- TEST 4: Logica Luci (Spot) ---
void testSpotLight() {
    std::cout << "[TEST] SpotLight Logic..." << std::endl;

    glm::vec3 direction(0, -1, 0);
    // Spot(name, parent, matrix, ambient, diffuse, specular, cutoff, direction)
    Eng::Spot* spot = new Eng::Spot("Spot", nullptr, glm::mat4(1.0f),
        glm::vec4(1), glm::vec4(1), glm::vec4(1),
        45.0f, direction);

    // Verifica Cutoff iniziale
    assert(areSame(spot->getCutoff(), 45.0f) && "Errore cutoff iniziale");

    // Verifica validazione Cutoff (valori > 90 dovrebbero fallire o resettarsi a 0 secondo Spot.cpp)
    spot->setCutoff(120.0f);
    assert(areSame(spot->getCutoff(), 0.0f) && "Errore validazione cutoff > 90");

    // Verifica setter valido
    spot->setCutoff(30.0f);
    assert(areSame(spot->getCutoff(), 30.0f) && "Errore setter cutoff");

    delete spot;
    std::cout << " -> PASSATO" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << " AVVIO TEST DI UNITÀ ENGINE " << std::endl;
    std::cout << "========================================" << std::endl;

    // Inizializziamo l'engine per avere il contesto OpenGL (necessario per le luci che chiamano glEnable)
    // Usiamo parametri fittizi
    Eng::Base::getInstance().init(argc, argv, "Grafica testing");

    try {
        testObject();
        testNodeHierarchy();
        testMatrices();
        testSpotLight();
    }
    catch (const std::exception& e) {
        std::cerr << "CRITICAL FAILURE: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "========================================" << std::endl;
    std::cout << " TUTTI I TEST SONO PASSATI CON SUCCESSO " << std::endl;
    std::cout << "========================================" << std::endl;

    // Pulizia
    Eng::Base::getInstance().free();

    return 0;
}