#ifndef MODEL_H
#define MODEL_H

#include <GL/glew.h>  
#include <GLFW/glfw3.h>
#include "math/Matrix4D.h"

#include "ShaderProgram.h"

/**
 * @class Model
 * Modelo para ser derivado a distintas figuras/mallas 
 */
class Model{

protected:

    /**
     * shader para el modelo
     */
    ShaderProgram* m_shaderProgram;
    GLuint VAO, VBO, EBO; 

    /**
     * matriz del modelo
     */
    linear::math::Matrix4D m_model_mat;

    /**
     * Inicializa vertices  
     */
    virtual void initGeometry() = 0; 
    
    /**
     * Inicializa buffers 
     */
    virtual void init() = 0; 


public: 

    /**
     * Constructor general para los modelos
     */
    Model(ShaderProgram* program)
        : m_shaderProgram{program}
        , VAO(0)
        , VBO(0)
        , EBO(0)
        , m_model_mat(linear::math::Matrix4D::identity())
    {

    }

    ~Model(){
        delete m_shaderProgram;
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }

    /**
     * Utiliza el ShaderProgram para renderizar el modelo a partir de las matrices
     * @param view Matriz de vista 
     * @param projection Matriz de proyeccion 
     */
    virtual void renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum modoDibujo) = 0;

    /**
     * Aplica transformaciones o animaciones 
     * @param deltaTime Referencia del tiempo transcurrido entre frames  
     */
    virtual void updateModel(float deltaTime) = 0;

    /**
     * Limpia recursos 
     */
    virtual void finish() = 0;

};

#endif