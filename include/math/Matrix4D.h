#ifndef MATRIX4D_H
#define MATRIX4D_H

#include <iostream>
#include <cassert>
#include <cmath>
#include "Vector3D.h"

// Namespace para organizar las clases matemáticas del proyecto
namespace linear::math {

    // Declaración anticipada para poder usar Vector4D dentro de Matrix4D
    struct Vector4D;

    // Representa una matriz de 4x4
    struct Matrix4D {
    private:
        // Arreglo interno: arr_2D[columna][fila]
        float arr_2D[4][4]{};

    public:
        // Constructor por default, inicializa en cero
        Matrix4D() = default;

        // Acceso por (fila, columna)
        inline float& operator()(int i, int j) {
            assert(i >= 0 && i < 4 && j >= 0 && j < 4);
            return arr_2D[j][i];
        }

        // Versión constante del acceso por (fila, columna)
        inline const float& operator()(int i, int j) const {
            assert(i >= 0 && i < 4 && j >= 0 && j < 4);
            return arr_2D[j][i];
        }

        // Devuelve puntero al primer elemento del arreglo
        const float* value_ptr() const {
            return &arr_2D[0][0];
        }

        // Construye la matriz identidad (diagonal de unos, resto ceros)
        static Matrix4D identity() {
            Matrix4D result;
            for (int i = 0; i < 4; i++)
                result(i, i) = 1.0f;
            return result;
        }

        // Construye la matriz de proyección en perspectiva
        // fov    -> campo de visión en radianes
        // aspect -> relación de aspecto (ancho/alto)
        // near   -> distancia al plano cercano de recorte
        // far    -> distancia al plano lejano de recorte
        static Matrix4D perspective(float fov, float aspect, float near, float far) {
            Matrix4D result;
            float tanHalfFOV = tanf(fov / 2.0f);

            result(0,0) = 1.0f / (aspect * tanHalfFOV);
            result(1,1) = 1.0f / tanHalfFOV;
            result(2,2) = -(far + near) / (far - near);
            result(3,2) = -1.0f;
            result(2,3) = -(2.0f * far * near) / (far - near);

            return result;
        }

        // Construye la matriz de vista
        // eye    -> posición de la cámara en el mundo
        // center -> punto al que apunta la cámara
        // up     -> vector que define "arriba" para la cámara
        static Matrix4D lookAt(const Vector3D& eye, const Vector3D& center, const Vector3D& up) {
            // Sistema de referencia local de la cámara
            Vector3D direction = Normalize(center - eye);
            Vector3D right     = Normalize(Cross(direction, up));
            Vector3D camera_up = Cross(right, direction);

            // Matriz de rotación que alinea el mundo con los ejes de la cámara
            Matrix4D R = identity();
            R(0,0) = right.x;      R(0,1) = right.y;      R(0,2) = right.z;
            R(1,0) = camera_up.x;  R(1,1) = camera_up.y;  R(1,2) = camera_up.z;
            R(2,0) = -direction.x; R(2,1) = -direction.y; R(2,2) = -direction.z;

            // Matriz de traslación que mueve el mundo al origen de la cámara
            Matrix4D T = identity();
            T(0,3) = -eye.x;
            T(1,3) = -eye.y;
            T(2,3) = -eye.z;

            return R * T;
        }

        // Construye una matriz de traslación a partir de un vector
        static Matrix4D translate(const Vector3D& v) {
            Matrix4D result = identity();
            result(0,3) = v.x;
            result(1,3) = v.y;
            result(2,3) = v.z;
            return result;
        }

        // Aplica una traslación sobre una matriz existente (equivalente a glm::translate)
        static Matrix4D translate(const Matrix4D& m, const Vector3D& v) {
            return m * translate(v);
        }

        // Construye una matriz de escalamiento a partir de un vector
        static Matrix4D scale(const Vector3D& v) {
            Matrix4D result;
            result(0,0) = v.x;
            result(1,1) = v.y;
            result(2,2) = v.z;
            result(3,3) = 1.0f;
            return result;
        }

        // Aplica un escalamiento sobre una matriz existente (equivalente a glm::scale)
        static Matrix4D scale(const Matrix4D& m, const Vector3D& v) {
            return m * scale(v);
        }

        // Construye una matriz de rotación alrededor del eje X
        static Matrix4D rotateX(float angle) {
            Matrix4D result = identity();
            float c = cosf(angle);
            float s = sinf(angle);
            result(1,1) = c;  result(1,2) = s;
            result(2,1) = -s; result(2,2) = c;
            return result;
        }

        // Construye una matriz de rotación alrededor del eje Y
        static Matrix4D rotateY(float angle) {
            Matrix4D result = identity();
            float c = cosf(angle);
            float s = sinf(angle);
            result(0,0) = c;  result(0,2) = -s;
            result(2,0) = s;  result(2,2) = c;
            return result;
        }

        // Construye una matriz de rotación alrededor del eje Z
        static Matrix4D rotateZ(float angle) {
            Matrix4D result = identity();
            float c = cosf(angle);
            float s = sinf(angle);
            result(0,0) = c;  result(0,1) = s;
            result(1,0) = -s; result(1,1) = c;
            return result;
        }

        // Construye una matriz de rotación alrededor de un eje arbitrario
        static Matrix4D rotate(float angle, const Vector3D& axis) {
            Matrix4D result = identity();
            Vector3D a = Normalize(axis);
            float c = cosf(angle);
            float s = sinf(angle);
            float t = 1.0f - c;

            result(0,0) = t*a.x*a.x + c;
            result(0,1) = t*a.x*a.y - s*a.z;
            result(0,2) = t*a.x*a.z + s*a.y;

            result(1,0) = t*a.x*a.y + s*a.z;
            result(1,1) = t*a.y*a.y + c;
            result(1,2) = t*a.y*a.z - s*a.x;

            result(2,0) = t*a.x*a.z - s*a.y;
            result(2,1) = t*a.y*a.z + s*a.x;
            result(2,2) = t*a.z*a.z + c;

            return result;
        }

        // Aplica una rotación sobre una matriz existente (equivalente a glm::rotate)
        static Matrix4D rotate(const Matrix4D& m, float angle, const Vector3D& axis) {
            return m * rotate(angle, axis);
        }

        // Multiplicación de dos matrices 4x4 (producto estándar fila por columna)
        friend Matrix4D operator*(const Matrix4D& a, const Matrix4D& b) {
            Matrix4D result;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++) {
                    float sum = 0;
                    for (int k = 0; k < 4; k++)
                        sum += a(i,k) * b(k,j);
                    result(i,j) = sum;
                }
            return result;
        }
    };

    // Representa un vector de 4 componentes, usado para coordenadas homogéneas
    struct Vector4D {
        float x{}, y{}, z{}, w{};

        // Constructor por default
        Vector4D() = default;

        // Constructor con los cuatro componentes, w=1 por default
        Vector4D(float _x, float _y, float _z, float _w = 1.0f)
            : x(_x), y(_y), z(_z), w(_w) {}

        // Convierte un Vector3D a Vector4D agregando la coordenada homogénea
        explicit Vector4D(const Vector3D& v, float _w = 1.0f)
            : x(v.x), y(v.y), z(v.z), w(_w) {}

        // Convierte de regreso a Vector3D dividiendo entre w si es necesario
        Vector3D toVector3D() const {
            if (w != 0 && w != 1.0f)
                return Vector3D(x/w, y/w, z/w);
            return Vector3D(x, y, z);
        }

        // Devuelve puntero al primer elemento para enviar a OpenGL
        const float* data() const { return &x; }
    };

    // Multiplicación de Matrix4D por Vector4D (transforma el vector con coordenadas homogéneas)
    inline Vector4D operator*(const Matrix4D& m, const Vector4D& v) {
        return Vector4D(
            m(0,0)*v.x + m(1,0)*v.y + m(2,0)*v.z + m(3,0)*v.w,
            m(0,1)*v.x + m(1,1)*v.y + m(2,1)*v.z + m(3,1)*v.w,
            m(0,2)*v.x + m(1,2)*v.y + m(2,2)*v.z + m(3,2)*v.w,
            m(0,3)*v.x + m(1,3)*v.y + m(2,3)*v.z + m(3,3)*v.w
        );
    }

    // Multiplicación de Matrix4D por Vector3D usando coordenadas homogéneas internamente
    inline Vector3D operator*(const Matrix4D& m, const Vector3D& v) {
        Vector4D v4(v, 1.0f);
        Vector4D result = m * v4;
        return result.toVector3D();
    }
}

#endif