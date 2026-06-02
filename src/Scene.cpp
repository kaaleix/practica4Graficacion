#include "Scene.h"

// Posición de la luz
static const linear::math::Vector3D LIGHT_POS(0.0f, 3.0f, 0.0f);

// Tamaño de la habitación (lado del cubo)
static const float ROOM_SIZE = 20.0f;

//si el mouse se movió rota la cámara FPS
void Scene::mouseMoveCallback(GLFWwindow* window, double xpos, double ypos)
{
    Scene* scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    scene->m_camera->processMouseMovement(
        static_cast<float>(xpos),
        static_cast<float>(ypos)
    );
}

// Inicialización
void Scene::init()
{
    m_window    = new WindowGL();
    m_lightPos  = LIGHT_POS;
    m_lastFrame = 0.0f;
    m_deltaTime = 0.0f;

    // Shader Phong compartido por habitación y modelos
    ShaderProgram* phong = new ShaderProgram(
        "shaders/vertex_phong.glsl",
        "shaders/fragment_phong.glsl"
    );
    m_shaderPrograms.push_back(phong);

    m_room = new Room(phong, ROOM_SIZE,
        "assets/textures/tiles.jpg",   // piso
        "assets/textures/marble.jpg",  // techo
        "assets/textures/wood.jpg",    // pared norte 
        "assets/textures/wood.jpg",    // pared sur  
        "assets/textures/metal.jpg",   // pared este 
        "assets/textures/metal.jpg"    // pared oeste 
    );

    // modelos dentro de la habitación 
    m_models.push_back(new ImportedModel(phong,
        "assets/obj/crash_tri.obj",
        "assets/textures/wood.jpg"));

    m_models.push_back(new ImportedModel(phong,
        "assets/obj/cisne_tri.obj",
        "assets/textures/marble.jpg"));

    m_models.push_back(new ImportedModel(phong,
        "assets/obj/base.obj",
        "assets/textures/metal.jpg"));

    m_models.push_back(new ImportedModel(phong,
        "assets/obj/foca_tri.obj",
        "assets/textures/tiles.jpg"));

    // escalamos los modelos
    m_models[0]->setScale(5.0f);
    m_models[1]->setScale(5.0f);
    m_models[2]->setScale(5.0f);
    m_models[3]->setScale(5.0f);

    // ajustamos posiciones
    m_models[0]->setPosition(-6.0f, 0.0f, 0.0f);
    m_models[1]->setPosition(-2.0f, 0.0f, 0.0f);
    m_models[2]->setPosition( 2.0f, 0.0f, 0.0f);
    m_models[3]->setPosition( 6.0f, 0.0f, 0.0f);

    // ajustamos camara
    m_camera = new FPSCamera(
        linear::math::Vector3D(0.0f, 0.0f, 10.0f)
    );

    // Ocultamos el cursor 
    glfwSetInputMode(m_window->getWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetWindowUserPointer(m_window->getWindow(), this);
    glfwSetCursorPosCallback(m_window->getWindow(), Scene::mouseMoveCallback);

    // Proyección en perspectiva
    m_projection = linear::math::Matrix4D::perspective(
        75.0f * 3.14159f / 180.0f,
        m_window->getAspectRation(),
        0.1f, 100.0f
    );
}

// Delta time
void Scene::updateDeltaTime()
{
    float currentFrame = static_cast<float>(glfwGetTime());
    m_deltaTime = currentFrame - m_lastFrame;
    m_lastFrame = currentFrame;
}

// Entrada de teclado y restricción de cámara
void Scene::processInput()
{
    GLFWwindow* win = m_window->getWindow();

    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(win, true);

    float speed = 8.0f * m_deltaTime;

    if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) m_camera->moveForward (speed);
    if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS) m_camera->moveBackward(speed);
    if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) m_camera->moveLeft    (speed);
    if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) m_camera->moveRight   (speed);

    // la cámara no puede salir del cubo
    float limit = ROOM_SIZE * 0.5f - 1.0f;
    linear::math::Vector3D pos = m_camera->getPosition();

    pos.x = std::max(-limit, std::min(limit, pos.x));
    pos.z = std::max(-limit, std::min(limit, pos.z));

    float limitY = ROOM_SIZE * 0.5f - 1.5f;
    pos.y = std::max(-limitY, std::min(limitY, pos.y));

    m_camera->setPosition(pos);
}

// Ciclo de renderizado
void Scene::render()
{
    glEnable(GL_DEPTH_TEST);

    while (!glfwWindowShouldClose(m_window->getWindow())) {
        updateDeltaTime();
        processInput();

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_view = m_camera->getViewMatrix();
        linear::math::Vector3D viewPos = m_camera->getPosition();

        m_room->renderRoom(m_view, m_projection, m_lightPos, viewPos);

        for (auto* model : m_models) {
            model->renderModel(
                m_view, m_projection,
                m_lightPos, viewPos,
                GL_TRIANGLES
            );
        }

        glfwSwapBuffers(m_window->getWindow());
        glfwPollEvents();
    }
}