#ifndef AXES_H
#define AXES_H

#include "math/Matrix4D.h"
#include "Model.h"

/**
 * @class Axes
 * Dibuja los tres ejes coordenados X, Y, Z como referencia visual del origen del mundo
 */
class Axes: public Model
{
private:
    /** Vértices de los tres ejes */
    GLfloat vertices[36];

    /** Índices que definen los pares de vértices para dibujar cada eje como línea */
    GLuint indices[6];

public:
    /**
     * Constructor que inicializa la geometría y los buffers en GPU
     * @param program ShaderProgram a utilizar para renderizar los ejes
     */
    Axes(ShaderProgram* program) : Model(program) {
        initGeometry();
        init();
        m_model_mat = linear::math::Matrix4D::identity();
    }

    /**
     * Define los vértices y colores de los tres ejes coordenados
     */
    void initGeometry() override;

    /**
     * Inicializa VAO, VBO y EBO en la GPU
     */
    void init() override;

    /**
     * Renderiza los ejes usando GL_LINES independientemente del modo de dibujo global
     */
    void renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum modoDibujo) override;

    void updateModel(float deltaTime) override;

    /**
     * Libera recursos de GPU
     */
    void finish() override;
};

#endif