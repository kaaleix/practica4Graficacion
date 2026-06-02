#ifndef SCENE_H
#define SCENE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>

#include "math/Matrix4D.h"
#include "WindowGL.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "models/ImportedModel.h"
#include "models/Room.h"
#include "FPSCamera.h"

/**
 * @class Scene
 * Escena 3D con habitación explorable, 4 modelos texturizados,
 * iluminación Phong y cámara FPS con restricción de movimiento.
 */
class Scene
{
private:
    WindowGL*                   m_window;
    std::vector<ShaderProgram*> m_shaderPrograms;
    std::vector<ImportedModel*> m_models;

    linear::math::Matrix4D m_view;
    linear::math::Matrix4D m_projection;

    FPSCamera* m_camera;
    Room*      m_room;

    /** Posición de la luz puntual en el mundo */
    linear::math::Vector3D m_lightPos;

    /** Delta time para movimiento suave independiente del framerate */
    float m_lastFrame;
    float m_deltaTime;

    void init();
    void processInput();
    void updateDeltaTime();

    static void mouseMoveCallback(GLFWwindow* window, double xpos, double ypos);

public:
    Scene() { init(); }

    ~Scene() {
        delete m_room;
        delete m_window;
        delete m_camera;
        for (auto* sh : m_shaderPrograms) delete sh;
        for (auto* m  : m_models)         delete m;
    }

    void render();
};

#endif