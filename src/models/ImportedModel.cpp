#include "models/ImportedModel.h"

void ImportedModel::initGeometry(){
    std::srand(std::time(nullptr));
    ModelImporter modelImporter = ModelImporter();
    modelImporter.parseOBJ(m_filePath);
    numVertices = modelImporter.getNumVertices();
    std::vector<float> verts = modelImporter.getVertices();
    std::vector<float> tcs = modelImporter.getTextureCoordinates();
    std::vector<float> normals = modelImporter.getNormals();
    max = modelImporter.getMax();
    min = modelImporter.getMin();

    // Cálculos para el bounding box
    linear::math::Vector3D centro(
        (max[0]+min[0])*0.5f,
        (max[1]+min[1])*0.5f,
        (max[2]+min[2])*0.5f
    );
    linear::math::Vector3D dimension(
        max[0]-min[0],
        max[1]-min[1],
        max[2]-min[2]
    );

    // Factor de escala para que el modelo quepa en una unidad
    float escalaFactor = 1.0f / std::max({dimension.x, dimension.y, dimension.z});

    // Escalar y centrar el modelo usando la bounding box
    linear::math::Matrix4D escalamiento = linear::math::Matrix4D::scale(
        linear::math::Matrix4D::identity(),
        linear::math::Vector3D(escalaFactor, escalaFactor, escalaFactor)
    );
    m_model_mat = linear::math::Matrix4D::translate(escalamiento, linear::math::Vector3D(-centro.x, -centro.y, -centro.z));

    int contador = 0;
    float randomR = 0.0f;
    float randomG = 0.0f;
    float randomB = 0.0f;

    for(int i = 0; i < numVertices; i++){
        contador = contador % 3;
        m_vertices.push_back(verts[i*3]);
        m_vertices.push_back(verts[i*3+1]);
        m_vertices.push_back(verts[i*3+2]);

        // Asignar un color aleatorio por cada triángulo (cada 3 vértices)
        if (contador == 0) {
            randomR = static_cast<float>(std::rand()) / RAND_MAX;
            randomG = static_cast<float>(std::rand()) / RAND_MAX;
            randomB = static_cast<float>(std::rand()) / RAND_MAX;
        }
        contador++;
        m_vertices.push_back(randomR);
        m_vertices.push_back(randomG);
        m_vertices.push_back(randomB);

        m_textCoords.push_back(tcs[i*2]);
        m_textCoords.push_back(tcs[i*2+1]);

        m_normalVecs.push_back(normals[i*3]);
        m_normalVecs.push_back(normals[i*3+1]);
        m_normalVecs.push_back(normals[i*3+2]);
    }
}

void ImportedModel::init(){
    glGenVertexArrays(1, &VAO);
    glGenBuffers(3, m_VBO);

    glBindVertexArray(VAO);

    if(m_vertices.size() > 0){
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[0]);
        glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(float), &m_vertices[0], GL_STATIC_DRAW);
    } else {
        std::cerr << "VERTICES ERROR" << std::endl;
    }

    if(m_textCoords.size() > 0){
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[1]);
        glBufferData(GL_ARRAY_BUFFER, m_textCoords.size() * sizeof(float), &m_textCoords[0], GL_STATIC_DRAW);
    } else {
        std::cerr << "TEXTURE COORDINATES ERROR" << std::endl;
    }

    if(m_normalVecs.size() > 0){
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO[2]);
        glBufferData(GL_ARRAY_BUFFER, m_normalVecs.size() * sizeof(float), &m_normalVecs[0], GL_STATIC_DRAW);
    } else {
        std::cerr << "NORMALS ERROR" << std::endl;
    }
}

void ImportedModel::renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum modoDibujo){
    m_shaderProgram->use();

    m_shaderProgram->setMat4x4("model", m_model_mat);
    m_shaderProgram->setMat4x4("view", view);
    m_shaderProgram->setMat4x4("projection", projection);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO[0]);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glDrawArrays(modoDibujo, 0, numVertices);
}

void ImportedModel::updateModel(float deltaTime){
    if (deltaTime == 0.0f)
        return;
    // Rotación en X
    if (deltaTime == 1.0f){
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f, linear::math::Vector3D(1.0f, 0.0f, 0.0f));
        return;
    }
    // Rotación en Y
    if (deltaTime == 2.0f){
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f, linear::math::Vector3D(0.0f, 1.0f, 0.0f));
        return;
    }
    // Rotación en Z
    if (deltaTime == 3.0f){
        m_model_mat = linear::math::Matrix4D::rotate(m_model_mat, 0.9f * 3.14159f / 180.0f, linear::math::Vector3D(0.0f, 0.0f, 1.0f));
        return;
    }
    // Escalar hacia arriba
    if (deltaTime == 4.0f){
        m_model_mat = linear::math::Matrix4D::scale(m_model_mat, linear::math::Vector3D(1.01f, 1.01f, 1.01f));
        return;
    }
    // Escalar hacia abajo
    if (deltaTime == 5.0f){
        m_model_mat = linear::math::Matrix4D::scale(m_model_mat, linear::math::Vector3D(0.99f, 0.99f, 0.99f));
        return;
    }
    // Traslación derecha
    if (deltaTime == 6.0f){
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(0.01f, 0.0f, 0.0f));
        return;
    }
    // Traslación izquierda
    if (deltaTime == 7.0f){
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(-0.01f, 0.0f, 0.0f));
        return;
    }
    // Traslación hacia adelante
    if (deltaTime == 8.0f){
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(0.0f, 0.0f, 0.01f));
        return;
    }
    // Traslación hacia atrás
    if (deltaTime == 9.0f){
        m_model_mat = linear::math::Matrix4D::translate(m_model_mat, linear::math::Vector3D(0.0f, 0.0f, -0.01f));
        return;
    }
}

// Imprime en terminal el número de vértices y caras del modelo actual
void ImportedModel::printInfo() const {
    std::cout << "Vertices: " << numVertices << std::endl;
    std::cout << "Caras: " << numVertices / 3 << std::endl;
}

void ImportedModel::finish(){
}