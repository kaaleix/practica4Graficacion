#ifndef IMPORTEDMODEL_H
#define IMPORTEDMODEL_H

#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

#include "math/Matrix4D.h"
#include "Model.h"
#include "obj_helpers/ModelImporter.h"

#define num_VBOs 3

/**
 * @class ImportedModel
 * Modelo que carga y visualiza una malla 3D desde un archivo OBJ
 */
class ImportedModel: public Model {
private:
    /** Ruta al archivo OBJ */
    const char* m_filePath;

    /** Número total de vértices del modelo */
    int numVertices;

    /** Buffers para vértices, coordenadas de textura y normales */
    GLuint m_VBO[num_VBOs];

    /** Vértices intercalados con color RGB por cara */
    std::vector<float> m_vertices;

    /** Coordenadas de textura */
    std::vector<float> m_textCoords;

    /** Vectores normales */
    std::vector<float> m_normalVecs;

    /** Punto máximo de la bounding box */
    std::vector<float> max;

    /** Punto mínimo de la bounding box */
    std::vector<float> min;

public:
    /**
     * Constructor que recibe el shader y la ruta del archivo OBJ
     */
    ImportedModel(ShaderProgram* program, const char* filePath)
        : Model(program)
        , m_filePath{filePath}
    {
        initGeometry();
        init();
    }

    /**
     * Lee el archivo OBJ, calcula la bounding box y asigna colores aleatorios por cara
     */
    void initGeometry() override;

    /**
     * Inicializa los VAO y VBOs en la GPU
     */
    void init() override;

    /**
     * Renderiza el modelo con las matrices de vista y proyección dadas
     */
    void renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum modoDibujo) override;

    /**
     * Aplica transformaciones al modelo según la tecla presionada
     */
    void updateModel(float deltaTime) override;

    /**
     * Devuelve el número de vértices del modelo
     */
    int getNumVertices() const { return numVertices; }

    /**
     * Imprime en terminal el número de vértices y caras del modelo
     */
    void printInfo() const;

    /**
     * Libera recursos
     */
    void finish() override;
};

#endif