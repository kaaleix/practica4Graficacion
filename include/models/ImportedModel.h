#ifndef IMPORTEDMODEL_H
#define IMPORTEDMODEL_H

#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

#include <GL/glew.h>
#include <soil2/SOIL2.h>

#include "math/Matrix4D.h"
#include "Model.h"
#include "obj_helpers/ModelImporter.h"

#define num_VBOs 3

/**
 * @class ImportedModel
 * Modelo que carga una malla OBJ con textura diffuse
 * y la renderiza con iluminación Phong.
 */
class ImportedModel : public Model {
private:
    const char* m_filePath;
    const char* m_texturePath;

    int    numVertices;
    GLuint m_VBO[num_VBOs];
    GLuint m_textureID;

    // Si el OBJ tiene coordenadas UV reales
    bool  m_hasUVs;

    // Color sólido de fallback cuando no hay UVs
    float m_colorR, m_colorG, m_colorB;

    std::vector<float> m_vertices;
    std::vector<float> m_textCoords;
    std::vector<float> m_normalVecs;

    std::vector<float> max;
    std::vector<float> min;

    void loadTexture();

public:
    ImportedModel(ShaderProgram* program,
                  const char*    filePath,
                  const char*    texturePath)
        : Model(program)
        , m_filePath   { filePath }
        , m_texturePath{ texturePath }
        , m_textureID  { 0 }
        , m_hasUVs     { false }
        , m_colorR     { 0.8f }
        , m_colorG     { 0.8f }
        , m_colorB     { 0.8f }
    {
        initGeometry();
        init();
        loadTexture();
    }

    void initGeometry() override;
    void init()         override;

    void renderModel(const linear::math::Matrix4D& view,
                     const linear::math::Matrix4D& projection,
                     GLenum modoDibujo) override;

    void renderModel(const linear::math::Matrix4D& view,
                     const linear::math::Matrix4D& projection,
                     const linear::math::Vector3D&  lightPos,
                     const linear::math::Vector3D&  viewPos,
                     GLenum modoDibujo);

    void updateModel(float deltaTime) override;

    /** Aplica una traslación adicional sobre la matriz del modelo */
    void setPosition(float x, float y, float z) {
        linear::math::Matrix4D T = linear::math::Matrix4D::translate(
            linear::math::Matrix4D::identity(),
            linear::math::Vector3D(x, y, z)
        );
        m_model_mat = T * m_model_mat;
    }

    void setScale(float s) {
        linear::math::Matrix4D S = linear::math::Matrix4D::scale(
            linear::math::Matrix4D::identity(),
            linear::math::Vector3D(s, s, s)
        );
        m_model_mat = S * m_model_mat;
    }

    int  getNumVertices() const { return numVertices; }
    void printInfo()      const;
    void finish()         override;
};

#endif