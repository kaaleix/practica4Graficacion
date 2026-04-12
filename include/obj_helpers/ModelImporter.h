#ifndef MODELIMPORTER_H
#define MODELIMPORTER_H

#include <vector>

/**
 * @class ModelImporter
 * Lee y parsea archivos OBJ, extrayendo vértices, normales y coordenadas de textura
 */
class ModelImporter {

private:
    /** Valores de posición (xyz) */
    std::vector<float> vertVals;

    /** Coordenadas de textura (uv) */
    std::vector<float> stVals;

    /** Vectores normales (xyz)*/
    std::vector<float> normVals;

    /** Vértices reordenados por cara */
    std::vector<float> triangleVerts;

    /** Coordenadas de textura reordenadas por cara */
    std::vector<float> textureCoords;

    /** Normales reordenadas por cara */
    std::vector<float> normals;

    /** Punto máximo de la bounding box (x, y, z mayores del modelo) */
    std::vector<float> max;

    /** Punto mínimo de la bounding box (x, y, z menores del modelo) */
    std::vector<float> min;

public:
    /**
     * Constructor por default
     */
    ModelImporter();

    /**
     * Lee el archivo OBJ y llena los vectores de vértices, normales y texturas
     * @param filePath Ruta al archivo OBJ
     */
    void parseOBJ(const char* filePath);

    /**
     * Devuelve el número total de vértices procesados (triángulos * 3)
     */
    int getNumVertices();

    /**
     * Devuelve los vértices reordenados
     */
    std::vector<float> getVertices();

    /**
     * Devuelve las coordenadas de textura reordenadas
     */
    std::vector<float> getTextureCoordinates();

    /**
     * Devuelve las normales reordenadas
     */
    std::vector<float> getNormals();

    /**
     * Devuelve el punto máximo de la bounding box
     */
    std::vector<float> getMax() { return max; }

    /**
     * Devuelve el punto mínimo de la bounding box
     */
    std::vector<float> getMin() { return min; }
};

#endif