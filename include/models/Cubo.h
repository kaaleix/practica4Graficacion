#ifndef CUBO_H
#define CUBO_H

#include "math/Matrix4D.h"
#include "Model.h"

/**
 * @class Cubo
 * Modelo de un cubo 3D con soporte para superficie y wireframe
 */
class Cubo: public Model
{
private:
    /** Vértices del cubo con posición (xyz) y color (rgb) para la superficie */
    GLfloat vertices[48];

    /** Índices para dibujar las 6 caras del cubo como triángulos */
    GLuint indices[36];

    /** Vértices del cubo para dibujar las aristas en wireframe */
    GLfloat aristas[48];

    /** VAO, VBO y EBO secundarios para el wireframe de las aristas */
    GLuint VAO2;
    GLuint VBO2;
    GLuint EBO2;

    /** Índices que definen los pares de vértices para dibujar las 12 aristas */
    GLuint indices2[24];

    /** Opción de posición inicial del cubo */
    int m_option;

    /** Ángulo acumulado para la animación de rotación */
    float m_angulo;

public:
    /**
     * Constructor que inicializa el cubo en una posición según la opción dada
     * @param program ShaderProgram a utilizar
     * @param option  Determina la posición inicial y comportamiento de animación
     */
    Cubo(ShaderProgram* program, int option) : Model(program), m_option{option} {
        initGeometry();
        init();
        m_model_mat = linear::math::Matrix4D::identity();
        if (option == 2)
            m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(-2.0f, 0.0f, -2.0f));
        if (option == 1)
            m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(2.0f, 0.0f, 2.0f));
    }

    /**
     * Define los vértices, colores e índices del cubo y sus aristas
     */
    void initGeometry() override;

    /**
     * Inicializa los VAO, VBO y EBO tanto para superficie como para wireframe
     */
    void init() override;

    /**
     * Renderiza la superficie del cubo y sus aristas superpuestas
     */
    void renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum modoDibujo) override;

    /**
     * Anima el cubo con rotación según la opción asignada
     */
    void updateModel(float deltaTime) override;

    /**
     * Libera recursos de GPU
     */
    void finish() override;
};

#endif