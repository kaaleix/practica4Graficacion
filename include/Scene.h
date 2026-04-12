#ifndef SCENE_H 
#define SCENE_H

#include <GL/glew.h>  
#include <GLFW/glfw3.h> 
#include "math/Matrix4D.h"
#include <vector>

#include "WindowGL.h"
#include "ShaderProgram.h"

#include "Model.h"
#include "models/Cubo.h"
#include "models/ImportedModel.h"
#include "models/Axes.h"

#include "OrbitCamera.h"

/**
 * @class Scene
 * Clase para modelar una escena que contiene una ventana, un shaderprogram y un modelo 
 */
class Scene
{
private:

    /**
     * La ventana donde se crea la escena
     */
    WindowGL* m_window; 

    /**
     * Vector que contiene los shaders para los diferentes modelos
     */
    std::vector<ShaderProgram*>  m_shaderPrograms;

    /**
     * Vector con los diferentes modelos
     */
    std::vector<Model*> m_models;

    /**
     * Matriz de la vista
     */
    linear::math::Matrix4D m_view;

    /**
     * Matriz de proyección
     */
    linear::math::Matrix4D m_projection;

    /**
     * Inicializacion 
     */
    void init();

    /**
     * Variables para manejar la camara
     */
    float m_lastX, m_lastY;

    float m_currentX, m_currentY;

    bool m_cameraMovement;

    OrbitCamera* m_camera;

public:

    Scene(){
        init();
    }

    ~Scene(){
        delete m_window;
        for (ShaderProgram* sh:m_shaderPrograms)
            delete sh;
    }

    /**
     * Ciclo de renderizado general 
     */
    void render(); 

    /**
     * Función para manejar los clicks
     */
    static void mouseCallback(GLFWwindow *window, int button,int action,int mods);

};
#endif