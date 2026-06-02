#include "models/Room.h"

// Constructor
Room::Room(ShaderProgram* program, float size,
           const char* texFloor, const char* texCeil,
           const char* texWallN, const char* texWallS,
           const char* texWallE, const char* texWallW)
    : Model(program)
    , m_size(size)
{
    m_model_mat = linear::math::Matrix4D::identity();

    float h = size * 0.5f;

    // piso
    buildFace(0,
        -h,-h,-h,   h,-h,-h,   h,-h, h,  -h,-h, h,
         0, 1, 0);

    // techo
    buildFace(1,
        -h, h, h,   h, h, h,   h, h,-h,  -h, h,-h,
         0,-1, 0);

    // pared norte
    buildFace(2,
         h,-h,-h,  -h,-h,-h,  -h, h,-h,   h, h,-h,
         0, 0, 1);

    // pared sur
    buildFace(3,
        -h,-h, h,   h,-h, h,   h, h, h,  -h, h, h,
         0, 0,-1);

    // pared este
    buildFace(4,
         h,-h, h,   h,-h,-h,   h, h,-h,   h, h, h,
        -1, 0, 0);

    // pared oeste
    buildFace(5,
        -h,-h,-h,  -h,-h, h,  -h, h, h,  -h, h,-h,
         1, 0, 0);

    // Cargamos las texturas en el mismo orden
    const char* paths[NUM_FACES] = {
        texFloor, texCeil, texWallN, texWallS, texWallE, texWallW
    };
    for (int i = 0; i < NUM_FACES; i++)
        loadTexture(i, paths[i]);
}

// Construye VAO/VBO de una cara
void Room::buildFace(int face,
                     float ax, float ay, float az,
                     float bx, float by, float bz,
                     float cx, float cy, float cz,
                     float dx, float dy, float dz,
                     float nx, float ny, float nz)
{
    float data[] = {
        ax, ay, az,  0.0f, 0.0f,  nx, ny, nz,  // v0 BL
        bx, by, bz,  1.0f, 0.0f,  nx, ny, nz,  // v1 BR
        cx, cy, cz,  1.0f, 1.0f,  nx, ny, nz,  // v2 TR
        dx, dy, dz,  0.0f, 1.0f,  nx, ny, nz,  // v3 TL
    };

    glGenVertexArrays(1, &m_faceVAO[face]);
    glGenBuffers     (1, &m_faceVBO[face]);

    glBindVertexArray(m_faceVAO[face]);
    glBindBuffer(GL_ARRAY_BUFFER, m_faceVBO[face]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(data), data, GL_STATIC_DRAW);

    // posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //UV
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
                          8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    //normal
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE,
                          8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

// Carga textura con SOIL2
void Room::loadTexture(int face, const char* path) {
    m_textures[face] = SOIL_load_OGL_texture(
        path,
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
    );
    if (m_textures[face] == 0)
        std::cerr << "Room: no se pudo cargar textura "
                  << path << " — " << SOIL_last_result() << std::endl;
}

// Renderiza las 6 caras con Phong
void Room::renderRoom(const linear::math::Matrix4D& view,
                      const linear::math::Matrix4D& projection,
                      const linear::math::Vector3D&  lightPos,
                      const linear::math::Vector3D&  viewPos)
{
    m_shaderProgram->use();

    m_shaderProgram->setMat4x4("model",      m_model_mat);
    m_shaderProgram->setMat4x4("view",       view);
    m_shaderProgram->setMat4x4("projection", projection);

    m_shaderProgram->setVec3("lightPos", lightPos);
    m_shaderProgram->setVec3("viewPos",  viewPos);

    // Luz más fuerte para que las paredes se vean bien iluminadas
    m_shaderProgram->setVec3("lightAmbient",  0.5f, 0.5f, 0.5f);
    m_shaderProgram->setVec3("lightDiffuse",  0.8f, 0.8f, 0.8f);
    m_shaderProgram->setVec3("lightSpecular", 0.3f, 0.3f, 0.3f);

    m_shaderProgram->setVec3  ("matAmbient",   1.0f, 1.0f, 1.0f);
    m_shaderProgram->setVec3  ("matSpecular",  0.1f, 0.1f, 0.1f);
    m_shaderProgram->setFloat ("matShininess", 8.0f);

    // EBO estático para dibujar el quad
    static const unsigned int quadIdx[] = { 0,1,2, 0,2,3 };
    static GLuint quadEBO = 0;
    if (quadEBO == 0) {
        glGenBuffers(1, &quadEBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     sizeof(quadIdx), quadIdx, GL_STATIC_DRAW);
    }

    for (int i = 0; i < NUM_FACES; i++) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_textures[i]);
        m_shaderProgram->setInt("textureDiffuse", 0);

        glBindVertexArray(m_faceVAO[i]);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}

void Room::renderModel(const linear::math::Matrix4D& view,
                       const linear::math::Matrix4D& projection,
                       GLenum)
{
    renderRoom(view, projection,
               linear::math::Vector3D(0.0f, 3.0f, 0.0f),
               linear::math::Vector3D(0.0f, 0.0f, 0.0f));
}