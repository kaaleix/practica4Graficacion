#include "models/ImportedModel.h"

// Lee el OBJ y llena los vectores de posición, UV y normales
void ImportedModel::initGeometry() {
    ModelImporter modelImporter;
    modelImporter.parseOBJ(m_filePath);

    numVertices = modelImporter.getNumVertices();
    std::vector<float> verts   = modelImporter.getVertices();
    std::vector<float> tcs     = modelImporter.getTextureCoordinates();
    std::vector<float> normals = modelImporter.getNormals();
    max = modelImporter.getMax();
    min = modelImporter.getMin();

    // Bounding box para centrar y normalizar el modelo
    linear::math::Vector3D centro(
        (max[0]+min[0]) * 0.5f,
        (max[1]+min[1]) * 0.5f,
        (max[2]+min[2]) * 0.5f
    );
    linear::math::Vector3D dimension(
        max[0]-min[0], max[1]-min[1], max[2]-min[2]
    );
    float escalaFactor = 1.0f / std::max({dimension.x, dimension.y, dimension.z});

    m_model_mat = linear::math::Matrix4D::scale(
        linear::math::Matrix4D::identity(),
        linear::math::Vector3D(escalaFactor, escalaFactor, escalaFactor)
    );
    m_model_mat = linear::math::Matrix4D::translate(
        m_model_mat,
        linear::math::Vector3D(-centro.x, -centro.y, -centro.z)
    );

    for (int i = 0; i < numVertices; i++) {
        m_vertices.push_back(verts[i*3]);
        m_vertices.push_back(verts[i*3+1]);
        m_vertices.push_back(verts[i*3+2]);

        m_textCoords.push_back(tcs[i*2]);
        m_textCoords.push_back(tcs[i*2+1]);

        m_normalVecs.push_back(normals[i*3]);
        m_normalVecs.push_back(normals[i*3+1]);
        m_normalVecs.push_back(normals[i*3+2]);
    }

    // Detectamos si las UVs son todas cero (modelo sin textura)
    float uvSum = 0.0f;
    for (float v : m_textCoords) uvSum += std::abs(v);
    m_hasUVs = (uvSum > 0.01f);
}

// Sube los tres VBOs a la GPU
void ImportedModel::init() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(3, m_VBO);
    glBindVertexArray(VAO);

    if (!m_vertices.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[0]);
        glBufferData(GL_ARRAY_BUFFER,
                     m_vertices.size() * sizeof(float),
                     m_vertices.data(), GL_STATIC_DRAW);
    }

    if (!m_textCoords.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[1]);
        glBufferData(GL_ARRAY_BUFFER,
                     m_textCoords.size() * sizeof(float),
                     m_textCoords.data(), GL_STATIC_DRAW);
    }

    if (!m_normalVecs.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[2]);
        glBufferData(GL_ARRAY_BUFFER,
                     m_normalVecs.size() * sizeof(float),
                     m_normalVecs.data(), GL_STATIC_DRAW);
    }

    glBindVertexArray(0);
}

// Carga la textura con SOIL2
void ImportedModel::loadTexture() {
    m_textureID = SOIL_load_OGL_texture(
        m_texturePath,
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
    );

    if (m_textureID == 0) {
        std::cerr << "ERROR: No se pudo cargar textura: "
                  << m_texturePath << std::endl;
        std::cerr << "SOIL: " << SOIL_last_result() << std::endl;
    }
}

// Render sin parámetros de luz
void ImportedModel::renderModel(const linear::math::Matrix4D& view,
                                const linear::math::Matrix4D& projection,
                                GLenum modoDibujo)
{
    linear::math::Vector3D defaultLight(0.0f, 5.0f, 0.0f);
    linear::math::Vector3D defaultView (0.0f, 0.0f, 3.0f);
    renderModel(view, projection, defaultLight, defaultView, modoDibujo);
}

// Render completo con iluminación Phong
void ImportedModel::renderModel(const linear::math::Matrix4D& view,
                                const linear::math::Matrix4D& projection,
                                const linear::math::Vector3D&  lightPos,
                                const linear::math::Vector3D&  viewPos,
                                GLenum modoDibujo)
{
    m_shaderProgram->use();

    // Matrices
    m_shaderProgram->setMat4x4("model",      m_model_mat);
    m_shaderProgram->setMat4x4("view",       view);
    m_shaderProgram->setMat4x4("projection", projection);

    // Textura y flag useTexture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
    m_shaderProgram->setInt  ("textureDiffuse", 0);
    m_shaderProgram->setFloat("useTexture", m_hasUVs ? 1.0f : 0.0f);
    m_shaderProgram->setVec3 ("solidColor", m_colorR, m_colorG, m_colorB);

    // Luz
    m_shaderProgram->setVec3("lightPos", lightPos);
    m_shaderProgram->setVec3("viewPos",  viewPos);

    m_shaderProgram->setVec3("lightAmbient", 0.4f, 0.4f, 0.4f);
    m_shaderProgram->setVec3  ("lightDiffuse",  0.9f, 0.9f, 0.9f);
    m_shaderProgram->setVec3  ("lightSpecular", 1.0f, 1.0f, 1.0f);

    // Material
    m_shaderProgram->setVec3  ("matAmbient",   1.0f, 1.0f, 1.0f);
    m_shaderProgram->setVec3  ("matSpecular",  0.3f, 0.3f, 0.3f);
    m_shaderProgram->setFloat ("matShininess", 32.0f);

    // Atributos
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO[0]);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO[1]);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO[2]);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(2);

    glDrawArrays(modoDibujo, 0, numVertices);
    glBindVertexArray(0);
}

// Transformaciones por teclado
void ImportedModel::updateModel(float deltaTime) {
    if (deltaTime == 0.0f) return;
    if (deltaTime == 1.0f) {
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f,
                      linear::math::Vector3D(1.0f, 0.0f, 0.0f)); return;
    }
    if (deltaTime == 2.0f) {
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f,
                      linear::math::Vector3D(0.0f, 1.0f, 0.0f)); return;
    }
    if (deltaTime == 3.0f) {
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f,
                      linear::math::Vector3D(0.0f, 0.0f, 1.0f)); return;
    }
    if (deltaTime == 4.0f) {
        m_model_mat = linear::math::Matrix4D::scale(m_model_mat,
                      linear::math::Vector3D(1.01f, 1.01f, 1.01f)); return;
    }
    if (deltaTime == 5.0f) {
        m_model_mat = linear::math::Matrix4D::scale(m_model_mat,
                      linear::math::Vector3D(0.99f, 0.99f, 0.99f)); return;
    }
    if (deltaTime == 6.0f) {
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat,
                      linear::math::Vector3D( 0.01f, 0.0f, 0.0f)); return;
    }
    if (deltaTime == 7.0f) {
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat,
                      linear::math::Vector3D(-0.01f, 0.0f, 0.0f)); return;
    }
    if (deltaTime == 8.0f) {
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat,
                      linear::math::Vector3D(0.0f, 0.0f,  0.01f)); return;
    }
    if (deltaTime == 9.0f) {
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat,
                      linear::math::Vector3D(0.0f, 0.0f, -0.01f)); return;
    }
}

void ImportedModel::printInfo() const {
    std::cout << "Vertices: " << numVertices << std::endl;
    std::cout << "Caras:    " << numVertices / 3 << std::endl;
}

void ImportedModel::finish() {}