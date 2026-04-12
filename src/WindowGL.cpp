#include "WindowGL.h"

/**
 * Inicializa GLFW, configura la versión de OpenGL y crea la ventana
 */
void WindowGL::InitGLFW() {
    if (!glfwInit()) {
        std::cerr << "FAILED TO INITIALIZE GLFW\n";
        exit(EXIT_FAILURE);
    }
    std::cout << "GLFW STARTED\n";

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, m_glfwMajor);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, m_glfwMinor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(m_width, m_height, m_name, NULL, NULL);

    if (!m_window) {
        std::cerr << "FAILED TO CREATE WINDOW\n";
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    // Vincular el contexto OpenGL a esta ventana
    glfwMakeContextCurrent(m_window);
    std::cout << "WINDOW CREATED\n";
}

/**
 * Inicializa GLEW para acceder a las extensiones de OpenGL
 */
void WindowGL::InitGLEW() {
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "FAILED TO INITIALIZE GLEW\n";
        exit(EXIT_FAILURE);
    }
    std::cout << "GLEW STARTED" << std::endl;
}