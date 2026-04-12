#include "models/Axes.h"

void Axes::initGeometry(){
    vertices[0] = 0.0f; vertices[1]  = 0.0f; vertices[2]  = 0.0f; vertices[3]  = 0.0f; vertices[4]  = 0.0f; vertices[5]  = 1.0f; // v0  ORigen 1   
    vertices[6]  = 1.0f; vertices[7]  = 0.0f; vertices[8]  = 0.0f; vertices[9]  =  0.0f; vertices[10] = 0.0f; vertices[11] = 1.0f; // v1 EJe x
    vertices[12] = 0.0f; vertices[13] =  0.0f; vertices[14] = 0.0f; vertices[15] =  1.0f; vertices[16] = 0.0f; vertices[17] = 0.0f; // v2 Origen
    vertices[18] =0.0f; vertices[19] =  1.0f; vertices[20] = 0.0f; vertices[21] = 1.0f; vertices[22] = 0.0f; vertices[23] = 0.0f; // v3 Eje y
    vertices[24] =0.0f; vertices[25] = 0.0f; vertices[26] =  0.0f; vertices[27] = 0.0f; vertices[28] = 1.0f; vertices[29] = 0.0f; // v4 origen
    vertices[30] = 0.0f; vertices[31] = 0.0f; vertices[32] =  1.0f; vertices[33] =  0.0f; vertices[34] = 1.0f; vertices[35] = 0.0f; // v5 Eje z

    indices[0] = 0;indices[1] = 1;
    indices[2] = 2;indices[3] = 3;
    indices[4] = 4;indices[5] = 5;
}

void Axes::init(){
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); 

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

}

void Axes::renderModel(const linear::math::Matrix4D& view, const linear::math::Matrix4D& projection, GLenum){
    m_shaderProgram->use();

    m_shaderProgram->setMat4x4("model", m_model_mat);
    m_shaderProgram->setMat4x4("view", view);
    m_shaderProgram->setMat4x4("projection", projection);

    glBindVertexArray(VAO);
    glDrawElements(GL_LINES, 18, GL_UNSIGNED_INT, 0);

}

void Axes::updateModel(float){
}

void Axes::finish(){
}