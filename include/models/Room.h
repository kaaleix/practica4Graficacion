#ifndef ROOM_H
#define ROOM_H

#include <GL/glew.h>
#include <soil2/SOIL2.h>
#include <iostream>

#include "math/Matrix4D.h"
#include "Model.h"
#include "ShaderProgram.h"

/**
 * @class Room
 * Habitación explorable
 * Cada cara tiene su propia textura
 * Las normales apuntan hacia el interior para iluminación correcta.
 */
class Room : public Model {
private:
    static const int NUM_FACES = 6;

    GLuint m_faceVAO[NUM_FACES];
    GLuint m_faceVBO[NUM_FACES];
    GLuint m_textures[NUM_FACES];

    float m_size;

    void loadTexture(int face, const char* path);

    /**
     * Construye el VAO/VBO de una cara con posición, UV y normal.
     * Los 4 vértices se dan en orden BL, BR, TR, TL vistos desde adentro.
     */
    void buildFace(int face,
                   float ax, float ay, float az,
                   float bx, float by, float bz,
                   float cx, float cy, float cz,
                   float dx, float dy, float dz,
                   float nx, float ny, float nz);

public:
    /**
     * @param program   ShaderProgram Phong compartido
     * @param size      Tamaño del lado del cubo
     * @param texFloor  Textura del piso
     * @param texCeil   Textura del techo
     * @param texWallN  Textura pared norte  (-Z)
     * @param texWallS  Textura pared sur    (+Z)
     * @param texWallE  Textura pared este   (+X)
     * @param texWallW  Textura pared oeste  (-X)
     */
    Room(ShaderProgram* program, float size,
         const char* texFloor,
         const char* texCeil,
         const char* texWallN,
         const char* texWallS,
         const char* texWallE,
         const char* texWallW);

    // Interfaz de Model, la construcción se hace en buildFace
    void initGeometry() override {}
    void init()         override {}
    void updateModel(float) override {}
    void finish()           override {}

    /**
     * Renderiza las 6 caras con iluminación Phong y sus texturas.
     */
    void renderRoom(const linear::math::Matrix4D& view,
                    const linear::math::Matrix4D& projection,
                    const linear::math::Vector3D&  lightPos,
                    const linear::math::Vector3D&  viewPos);

    void renderModel(const linear::math::Matrix4D& view,
                     const linear::math::Matrix4D& projection,
                     GLenum modoDibujo) override;

    /** Tamaño del cubo, usado por Scene para restringir la cámara */
    float getSize() const { return m_size; }
};

#endif