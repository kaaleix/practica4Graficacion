#include "FPSCamera.h"

// Constructor
FPSCamera::FPSCamera(linear::math::Vector3D position, float yaw, float pitch)
    : m_position  { position }
    , m_front     { linear::math::Vector3D(0.0f, 0.0f, -1.0f) }
    , m_up        { linear::math::Vector3D(0.0f, 1.0f,  0.0f) }
    , m_yaw       { yaw }
    , m_pitch     { pitch }
    , m_sensitivity{ 0.1f }
    , m_firstMouse{ true }
    , m_lastX     { 0.0f }
    , m_lastY     { 0.0f }
{
    // Calculamos front/right/up correctos desde el yaw y pitch iniciales
    updateVectors();
}

// Recalcula los vectores de orientación a partir de yaw y pitch
void FPSCamera::updateVectors()
{
    // Convertimos yaw y pitch de grados a radianes para las funciones de C++
    float yawRad   = m_yaw   * 3.14159f / 180.0f;
    float pitchRad = m_pitch * 3.14159f / 180.0f;

    // El vector front apunta en la dirección que combinan yaw y pitch
    linear::math::Vector3D front;
    front.x = std::cos(pitchRad) * std::cos(yawRad);
    front.y = std::sin(pitchRad);
    front.z = std::cos(pitchRad) * std::sin(yawRad);
    m_front = linear::math::Normalize(front);

    // Right = front × worldUp  (perpendicular al plano de vista)
    linear::math::Vector3D worldUp(0.0f, 1.0f, 0.0f);
    m_right = linear::math::Normalize(linear::math::Cross(m_front, worldUp));

    // Up de la cámara = right × front 
    m_up = linear::math::Normalize(linear::math::Cross(m_right, m_front));
}

// Matriz de vista
linear::math::Matrix4D FPSCamera::getViewMatrix() const
{
    // lookAt(ojo, punto_que_mira, up)
    // El punto que mira es simplemente posición + front
    return linear::math::Matrix4D::lookAt(
        m_position,
        m_position + m_front,
        m_up
    );
}

// Movimiento por teclado
void FPSCamera::moveForward(float speed)
{
    m_position = m_position + m_front * speed;
}

void FPSCamera::moveBackward(float speed)
{
    m_position = m_position - m_front * speed;
}

void FPSCamera::moveLeft(float speed)
{
    m_position = m_position - m_right * speed;
}

void FPSCamera::moveRight(float speed)
{
    m_position = m_position + m_right * speed;
}

// Rotación por mouse
void FPSCamera::processMouseMovement(float xpos, float ypos)
{
    // El primer frame guardamos la posición sin mover nada
    if (m_firstMouse) {
        m_lastX      = xpos;
        m_lastY      = ypos;
        m_firstMouse = false;
        return;
    }

    // Delta de movimiento del mouse respecto al frame anterior
    float xoffset = (xpos - m_lastX) * m_sensitivity;
    float yoffset = (m_lastY - ypos) * m_sensitivity; //Y crece hacia abajo
    m_lastX = xpos;
    m_lastY = ypos;

    m_yaw   += xoffset;
    m_pitch += yoffset;

    // Limitamos pitch para no voltear la cámara hacia atrás
    m_pitch = std::min( 89.0f, m_pitch);
    m_pitch = std::max(-89.0f, m_pitch);

    // Recalculamos los vectores con los nuevos ángulos
    updateVectors();
}