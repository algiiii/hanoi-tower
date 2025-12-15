#include "engine.h"

#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <iostream>
#include <string>

// ------------------------------------------------------------
// Helpers (solo per questo .cpp)
// ------------------------------------------------------------
namespace
{
    static bool nameContains(const std::string& s, const std::string& needle)
    {
        return s.find(needle) != std::string::npos;
    }

    // Shadow matrix per proiezione su piano (A,B,C,D) da luce L (x,y,z,w)
    static glm::mat4 makeShadowMatrix(const glm::vec4& plane, const glm::vec4& lightPos)
    {
        const float A = plane.x, B = plane.y, C = plane.z, D = plane.w;
        const float lx = lightPos.x, ly = lightPos.y, lz = lightPos.z, lw = lightPos.w;

        const float dot = A * lx + B * ly + C * lz + D * lw;

        glm::mat4 S(0.0f);

        // Riga 0
        S[0][0] = dot - lx * A;  S[1][0] = -lx * B;  S[2][0] = -lx * C;  S[3][0] = -lx * D;
        // Riga 1
        S[0][1] = -ly * A;   S[1][1] = dot - ly * B; S[2][1] = -ly * C;  S[3][1] = -ly * D;
        // Riga 2
        S[0][2] = -lz * A;   S[1][2] = -lz * B;  S[2][2] = dot - lz * C; S[3][2] = -lz * D;
        // Riga 3
        S[0][3] = -lw * A;   S[1][3] = -lw * B;  S[2][3] = -lw * C;  S[3][3] = dot - lw * D;

        return S;
    }
}

// ------------------------------------------------------------
// Eng::List implementation
// ------------------------------------------------------------
Eng::List::List(std::string name)
    : Object(name), numberLights(0)
{
}

void Eng::List::increaseLightNumber()
{
    this->numberLights++;
}

void Eng::List::pass(Node* node, glm::mat4 M)
{
    // Update current transformation:
    M = M * node->getMatrix();

    // Append this node to the list:
    Instance inst{};
    inst.nodePtr = node;
    inst.nodeWorldMatrix = M;

    // Recursively pass all child nodes:
    Eng::Light* lightNode = dynamic_cast<Eng::Light*>(node);

    if (lightNode != nullptr)
    {
        if (this->numberLights < 8)
        {
            lightNode->setLightNumber(this->numberLights);
            increaseLightNumber();
            this->instances.insert(this->instances.begin(), inst);
        }
    }
    else
    {
        this->instances.push_back(inst);
    }

    for (auto& childNode : node->getChildren())
    {
        this->pass(childNode, M);
    }
}

void Eng::List::render(const glm::mat4& C) const
{
    for (auto& inst : this->instances)
    {
        glm::mat4 modelview = C * inst.nodeWorldMatrix;
        inst.nodePtr->render(modelview);
    }
}

void Eng::List::renderShadows(const glm::mat4& C) const
{
    const Instance* table = nullptr;
    const Instance* spotCone = nullptr;
    const Instance* roomTable = nullptr;

    for (const auto& inst : this->instances)
    {
        if (!inst.nodePtr) continue;

        const std::string& n = inst.nodePtr->getName();
        if (n == "Table")          table = &inst;
        else if (n == "SpotCone")  spotCone = &inst;
        else if (n == "RoomTable") roomTable = &inst;

        if (table && roomTable && spotCone) break;
    }

    if (!table || !roomTable || !spotCone)
        return;

    auto buildShadowMatrixPoint = [](const glm::vec4& plane, const glm::vec4& lightPosWorld) -> glm::mat4
        {
            float dot = plane.x * lightPosWorld.x +
                plane.y * lightPosWorld.y +
                plane.z * lightPosWorld.z +
                plane.w * lightPosWorld.w;

            glm::mat4 S(0.0f);

            S[0][0] = dot - lightPosWorld.x * plane.x;
            S[1][0] = -lightPosWorld.x * plane.y;
            S[2][0] = -lightPosWorld.x * plane.z;
            S[3][0] = -lightPosWorld.x * plane.w;

            S[0][1] = -lightPosWorld.y * plane.x;
            S[1][1] = dot - lightPosWorld.y * plane.y;
            S[2][1] = -lightPosWorld.y * plane.z;
            S[3][1] = -lightPosWorld.y * plane.w;

            S[0][2] = -lightPosWorld.z * plane.x;
            S[1][2] = -lightPosWorld.z * plane.y;
            S[2][2] = dot - lightPosWorld.z * plane.z;
            S[3][2] = -lightPosWorld.z * plane.w;

            S[0][3] = -lightPosWorld.w * plane.x;
            S[1][3] = -lightPosWorld.w * plane.y;
            S[2][3] = -lightPosWorld.w * plane.z;
            S[3][3] = dot - lightPosWorld.w * plane.w;

            return S;
        };

    // Luce (puntiforme) dal nodo SpotCone
    glm::vec3 lp = glm::vec3(spotCone->nodeWorldMatrix[3]);
    glm::vec4 L(lp, 1.0f);

    // ---------- Piano del RoomTable (robusto): y del pivot in WORLD ----------
    // Piano: y = yRoom  ->  0*x + 1*y + 0*z - yRoom = 0
    const float ROOMTABLE_HEIGHT_H = 47.714f;          
    const float yRoom = roomTable->nodeWorldMatrix[3].y;
    const float yRoomTop = yRoom + ROOMTABLE_HEIGHT_H * 0.5f;  // pivot al centro => top = y + H/2

    glm::vec4 planeRoom(0.f, 1.f, 0.f, -yRoomTop);

    glm::mat4 S_table_to_room = buildShadowMatrixPoint(planeRoom, L);


    // ---------- Piano TOP della Table (pivot al centro, H nota) ----------
    glm::vec3 nLocal(0.f, 1.f, 0.f);
    glm::mat3 invTrT = glm::transpose(glm::inverse(glm::mat3(table->nodeWorldMatrix)));
    glm::vec3 nTableWorld = glm::normalize(invTrT * nLocal);

    const float TABLE_HEIGHT_H = 2.706f;
    const float TOP_LOCAL_Y = TABLE_HEIGHT_H * 0.5f; // 1.353f

    glm::vec3 pOnTable = glm::vec3(table->nodeWorldMatrix * glm::vec4(0, TOP_LOCAL_Y, 0, 1));
    pOnTable += nTableWorld * 0.001f; // micro-offset solo anti z-fighting

    glm::vec4 planeTable(nTableWorld, -glm::dot(nTableWorld, pOnTable));

    glm::mat4 S_objs_to_table = buildShadowMatrixPoint(planeTable, L);

    // ---------- Draw pass ombre ----------
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_POLYGON_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-8.0f, -8.0f);

    glDepthMask(GL_FALSE);

    // helper per evitare duplicazione
    auto drawShadow = [&](const Instance* inst, const glm::mat4& S, float alpha)
        {
            if (!inst || !inst->nodePtr) return;

            // forza lo stato (nel caso render() lo resetti)
            glDisable(GL_LIGHTING);
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_CULL_FACE);
            glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
            glColor4f(0.f, 0.f, 0.f, alpha);

            glm::mat4 mvShadow = C * (S * inst->nodeWorldMatrix);
            inst->nodePtr->render(mvShadow);
        };

    // 1) Ombra della Table sul RoomTable
    drawShadow(table, S_table_to_room, 0.35f);

    // 2) Ombre di Peg + Disk sulla Table
    for (const auto& inst : this->instances)
    {
        if (!inst.nodePtr) continue;

        const std::string& name = inst.nodePtr->getName();
        const bool isPeg = (name == "Peg01" || name == "Peg02" || name == "Peg03");
        const bool isDisk = (name.rfind("Disk", 0) == 0); // "Disk..."

        if (!isPeg && !isDisk)
            continue;

        drawShadow(&inst, S_objs_to_table, 0.45f);
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDepthFunc(GL_LESS);
    glPopAttrib();
}




Eng::Node* Eng::List::peek()
{
    return this->instances.front().nodePtr;
}

void Eng::List::emptyList()
{
    this->instances.clear();
    this->numberLights = 0;
}
