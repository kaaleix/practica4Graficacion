#include "Scene.h"

/**
 * detecta click izquierdo para activar el movimiento de cámara
 */
void Scene::mouseCallback(GLFWwindow *window, int button, int action, int mods)
{
    Scene* instance = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    mods = 0;
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double currX, currY = mods;
        glfwGetCursorPos(window, &currX, &currY);
        instance->m_lastX = (float)currX;
        instance->m_lastY = (float)currY;
        instance->m_cameraMovement = true;
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
    {
        instance->m_cameraMovement = false;
    }
}

/**
 * Inicializa la ventana, shaders, modelos y cámara
 */
void Scene::init(){
    m_window = new WindowGL();
    glfwSetWindowUserPointer(m_window->getWindow(), this);
    glfwSetMouseButtonCallback(m_window->getWindow(), Scene::mouseCallback);

    ShaderProgram* m_shaderProgram = new ShaderProgram("shaders/vertex_shader.glsl", "shaders/frag_shader.glsl");
    m_shaderPrograms.push_back(m_shaderProgram);

    // Carga de modelos OBJ
    m_models.push_back(new ImportedModel(m_shaderProgram, "assets/obj/Teapot.obj"));
    m_models.push_back(new ImportedModel(m_shaderProgram, "assets/obj/bunny.obj"));
    m_models.push_back(new ImportedModel(m_shaderProgram, "assets/obj/base.obj"));
    m_models.push_back(new ImportedModel(m_shaderProgram, "assets/obj/dragon.obj"));
    m_models.push_back(new ImportedModel(m_shaderProgram, "assets/obj/Happy_Buddha.obj"));
    m_models.push_back(new Axes(m_shaderProgram));

    m_camera = new OrbitCamera(
        linear::math::Vector3D(2.0f, 1.0f, 2.0f),
        linear::math::Vector3D(0.0f, 0.5f, 0.0f),
        linear::math::Vector3D(0.0f, 1.0f, 0.0f)
    );
    m_view = m_camera->getMatrix();

    // Matriz de proyección en perspectiva
    m_projection = linear::math::Matrix4D::perspective(
        45.0f * 3.14159f / 180.0f,
        m_window->getAspectRation(),
        0.1f, 100.0f
    );
}

/**
 * Ciclo principal de renderizado
 */
void Scene::render() {

    Model* model1 = m_models[0];
    Model* axes   = m_models[5];
    Model* modelAnterior = nullptr;

    float rotation = 0.0f;
    GLenum mode = GL_TRIANGLES;

    glEnable(GL_DEPTH_TEST);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    while (!glfwWindowShouldClose(m_window->getWindow())) {

        // Salir con ESC
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(m_window->getWindow(), true);

        // Resetear cámara con ENTER
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_ENTER) == GLFW_PRESS) {
            delete m_camera;
            m_camera = new OrbitCamera(
                linear::math::Vector3D(2.0f, 1.0f, 2.0f),
                linear::math::Vector3D(0.0f, 0.5f, 0.0f),
                linear::math::Vector3D(0.0f, 1.0f, 0.0f)
            );
        }

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Renderizado del modelo activo y los ejes
        model1->renderModel(m_view, m_projection, mode);
        axes->renderModel(m_view, m_projection, mode);

        glfwSwapBuffers(m_window->getWindow());
        glfwPollEvents();

        model1->updateModel(rotation);

        // Movimiento de cámara con mouse
        if (m_cameraMovement) {
            double currX, currY = 0;
            glfwGetCursorPos(m_window->getWindow(), &currX, &currY);
            m_currentX = (float)currX;
            m_currentY = (float)currY;
            m_camera->rotate(m_lastX, m_lastY, m_currentX, m_currentY);
            m_camera->setPos(m_lastX, m_lastY, m_currentX, m_currentY);
        }
        m_view = m_camera->getMatrix();

        // Modos de visualización
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_A) == GLFW_PRESS)
            mode = GL_LINES;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_P) == GLFW_PRESS)
            mode = GL_POINTS;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_T) == GLFW_PRESS)
            mode = GL_TRIANGLES;

        // Selección de modelo activo
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_1) == GLFW_PRESS)
            model1 = m_models[0];
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_2) == GLFW_PRESS)
            model1 = m_models[1];
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_3) == GLFW_PRESS)
            model1 = m_models[2];
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_4) == GLFW_PRESS)
            model1 = m_models[3];
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_5) == GLFW_PRESS)
            model1 = m_models[4];

        // Imprimir info del modelo solo cuando cambia
        if (model1 != modelAnterior) {
            static_cast<ImportedModel*>(model1)->printInfo();
            modelAnterior = model1;
        }

        // Transformaciones del modelo, se reinicia cada frame
        rotation = 0.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_X) == GLFW_PRESS) rotation = 1.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_Y) == GLFW_PRESS) rotation = 2.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_Z) == GLFW_PRESS) rotation = 3.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_E) == GLFW_PRESS) rotation = 4.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_W) == GLFW_PRESS) rotation = 5.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_RIGHT) == GLFW_PRESS) rotation = 6.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_LEFT)  == GLFW_PRESS) rotation = 7.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_UP)    == GLFW_PRESS) rotation = 8.0f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_DOWN)  == GLFW_PRESS) rotation = 9.0f;

        // Movimiento libre de cámara en el espacio
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_R) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x + 0.1f, pos.y, pos.z));
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_L) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x - 0.1f, pos.y, pos.z));
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_U) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x, pos.y + 0.1f, pos.z));
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_D) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x, pos.y - 0.1f, pos.z));
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_F) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x, pos.y, pos.z + 0.1f));
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_B) == GLFW_PRESS) {
            linear::math::Vector3D pos = m_camera->getPosition();
            m_camera->setPosition(linear::math::Vector3D(pos.x, pos.y - 0.1f, pos.z - 0.1f));
        }
    }
}