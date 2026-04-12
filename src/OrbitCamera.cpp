#include "OrbitCamera.h"

/**
 * Calcula los nuevos ángulos theta y phi a partir del movimiento del mouse
 */
void OrbitCamera::getAngles(float initX, float initY, float currX, float currY, float& outTheta, float& outPhi)
{
    float epsilon = 0.01f;
    outTheta = m_theta + ((currX - initX) / 10000.0f);
    outPhi = std::min(
        std::max(m_phi + ((currY - initY) / 10000.0f), -2.0f * (float)std::atan(1.0f) + epsilon),
        2.0f * (float)std::atan(1.0f) - epsilon
    );
}

linear::math::Matrix4D OrbitCamera::getMatrix()
{
    return linear::math::Matrix4D::lookAt(m_pos, m_coi, m_up);
}

/**
 * Actualiza los ángulos internos una vez que el mouse dejó de moverse
 */
void OrbitCamera::setPos(float initX, float initY, float currX, float currY)
{
    float theta, phi;
    getAngles(initX, initY, currX, currY, theta, phi);
    m_theta = theta;
    m_phi   = phi;
}

/**
 * Recalcula la posición de la cámara en coordenadas esféricas según el movimiento del mouse
 */
void OrbitCamera::rotate(float initX, float initY, float currX, float currY)
{
    float theta, phi;
    getAngles(initX, initY, currX, currY, theta, phi);
    m_pos = linear::math::Vector3D(
        m_coi.x + m_radius * std::cos(phi) * std::cos(theta),
        m_coi.y + m_radius * std::sin(phi),
        m_coi.z + m_radius * std::cos(phi) * std::sin(theta)
    );
}