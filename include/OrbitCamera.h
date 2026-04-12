#ifndef ORBITCAMERA_H 
#define ORBITCAMERA_H
#include "math/Matrix4D.h"
#include <cmath>
#include <algorithm>

class OrbitCamera
{
    private:
        /** la posición de la cámara en coordenadas rectangulares */
        linear::math::Vector3D m_pos;

        /** el centro de atención */
        linear::math::Vector3D m_coi;

        /** Vector perpendicular a la cámara */
        linear::math::Vector3D m_up;

        float m_radius;

        float m_theta;

        /** ángulo en el plano */
        float m_phi;

        /**
         * Función auxiliar para calcular los ángulos a partir del movimiento del mouse
         */
        void getAngles(float initX, float initY, float currX, float currY, float& outTheta, float& outPhi);

    public:

        /**
         * Constructor que recibe las coordenadas cartesianas y las convierte a esféricas
         */
        OrbitCamera(linear::math::Vector3D pos, linear::math::Vector3D coi, linear::math::Vector3D up)
        : m_pos{pos}
        , m_coi{coi}
        , m_up{up}
        {
            m_radius = linear::math::Distance(m_pos, m_coi);
            linear::math::Vector3D direction = m_pos - m_coi;
            m_theta = std::atan2(direction.z, direction.x);
            m_phi  = std::atan2(direction.y, direction.z);
        }

        /**
         * Devuelve la matriz de vista
         */
        linear::math::Matrix4D getMatrix();

        /**
         * Fija los ángulos una vez que se terminó de mover el mouse
         */
        void setPos(float initX, float initY, float currX, float currY);

        /**
         * Determina la posición final de la cámara al rotar
         */
        void rotate(float initX, float initY, float currX, float currY);

        /**
         * Regresa la posición actual de la cámara
         */
        linear::math::Vector3D getPosition() {
            return m_pos;
        }

        /**
         * Asigna una nueva posición a la cámara y recalcula los ángulos
         */
        void setPosition(linear::math::Vector3D pos) {
            m_pos = pos;
            m_radius = linear::math::Distance(m_pos, m_coi);
            linear::math::Vector3D direction = m_pos - m_coi;
            m_theta = std::atan2(direction.z, direction.x);
            m_phi   = std::atan2(direction.y, direction.z);
        }
};

#endif