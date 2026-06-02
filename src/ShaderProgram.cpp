#include "ShaderProgram.h"

/**
 * Lee el código fuente de un shader desde un archivo de texto
 */
std::string ShaderProgram::readShaderSource(const char* filePath) {
    std::ifstream fileStream(filePath, std::ios::in);
    if (!fileStream) {
        std::cerr << "ERROR: Cannot open shader file: " << filePath << std::endl;
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(fileStream)),
                         std::istreambuf_iterator<char>());
    return content;
}

void ShaderProgram::shaderLog(GLuint shader_id) const {
    GLint len = 0;
    glGetShaderiv(shader_id, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
        std::vector<char> log(len);
        glGetShaderInfoLog(shader_id, len, nullptr, log.data());
        std::cerr << "SHADER INFO LOG: " << log.data() << std::endl;
    }
}

void ShaderProgram::programLog() const {
    GLint len = 0;
    glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
        std::vector<char> log(len);
        glGetProgramInfoLog(m_id, len, nullptr, log.data());
        std::cerr << "PROGRAM INFO LOG: " << log.data() << std::endl;
    }
}

/**
 * Compila un shader del tipo dado (vertex o fragment) a partir de su código fuente
 */
GLuint ShaderProgram::compileShader(GLenum type, const std::string& src) {
    GLuint id = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(id, 1, &c, nullptr);
    glCompileShader(id);

    GLint status;
    glGetShaderiv(id, GL_COMPILE_STATUS, &status);
    if (!status) {
        std::string kind = (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");
        std::cerr << kind << " SHADER ERROR" << std::endl;
        shaderLog(id);
    }
    return id;
}

/**
 * Enlaza el vertex shader y el fragment shader en un programa de OpenGL
 */
void ShaderProgram::compileProgram(GLuint vertex_shader, GLuint fragment_shader) {
    m_id = glCreateProgram();
    glAttachShader(m_id, vertex_shader);
    glAttachShader(m_id, fragment_shader);
    glLinkProgram(m_id);

    GLint linked;
    glGetProgramiv(m_id, GL_LINK_STATUS, &linked);
    if (linked != GL_TRUE) {
        std::cerr << "PROGRAM LINKING FAILED" << std::endl;
        programLog();
    }

    // Los shaders individuales ya no son necesarios después de linkear
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
}

/**
 * Envía un vec3 al shader usando tres floats separados
 */
void ShaderProgram::setVec3(const std::string& name, float x, float y, float z) const {
    glUniform3f(glGetUniformLocation(m_id, name.c_str()), x, y, z);
}

/**
 * Envía un Vector3D propio al shader usando su puntero interno
 */
void ShaderProgram::setVec3(const std::string& name, linear::math::Vector3D vector) const {
    glUniform3fv(glGetUniformLocation(m_id, name.c_str()), 1, vector.data());
}

/**
 * Envía una Matrix4D propia al shader
 */
void ShaderProgram::setMat4x4(const std::string& name, const linear::math::Matrix4D& value) const {
    glUniformMatrix4fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, value.value_ptr());
}

/**
 * Envía un float al shader
 */
void ShaderProgram::setFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(m_id, name.c_str()), value);
}

/**
 * Envía un entero al shader
 */
void ShaderProgram::setInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(m_id, name.c_str()), value);
}