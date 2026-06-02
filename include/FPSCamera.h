#ifndef FPSCAMERA_H
#define FPSCAMERA_H

#include "math/Matrix4D.h"
#include <cmath>
#include <algorithm>

/**
 * @class FPSCamera
 * Cámara en primera persona con movimiento libre.
 * Guarda internamente los vectores front/right/up y los
 * recalcula en cada movimiento de mouse para construir
 * la matriz de vista con lookAt.
 */
class FPSCamera
{
private:
    linear::math::Vector3D m_position;
    linear::math::Vector3D m_front;
    linear::math::Vector3D m_right;
    linear::math::Vector3D m_up;

    float m_yaw;        // rotación horizontal (izq/der)
    float m_pitch;      // rotación vertical (arriba/abajo)
    float m_sensitivity;

    bool  m_firstMouse;
    float m_lastX;
    float m_lastY;

    /** Recalcula front/right/up a partir de yaw y pitch */
    void updateVectors();

public:
    FPSCamera(linear::math::Vector3D position,
              float yaw   = -90.0f,
              float pitch =   0.0f);

    linear::math::Matrix4D getViewMatrix() const;
    linear::math::Vector3D getPosition()   const { return m_position; }
    linear::math::Vector3D getFront()      const { return m_front; }

    /** Permite corregir la posición desde fuera (para restricción de habitación) */
    void setPosition(linear::math::Vector3D pos) { m_position = pos; }

    void moveForward (float speed);
    void moveBackward(float speed);
    void moveLeft    (float speed);
    void moveRight   (float speed);

    void processMouseMovement(float xpos, float ypos);
};

#endif