#ifndef MATRIX3D_H
#define MATRIX3D_H

#include <iostream>
#include <cassert>
#include "Vector3D.h"

// Namespace para organizar las clases matemáticas del proyecto
namespace linear::math {

    // Representa una matriz de 3x3
    struct Matrix3D {
        private:
            // Arreglo interno: arr_2D[columna][fila]
            float arr_2D[3][3]{};

        public:
            // Constructor por default, inicializa en cero
            Matrix3D() = default;

            // Constructor con los 9 elementos de la matriz
            Matrix3D(   float m_00, float m_01, float m_02,
                        float m_10, float m_11, float m_12,
                        float m_20, float m_21, float m_22
            ):          arr_2D{ {m_00, m_10, m_20},
                                {m_01, m_11, m_21},
                                {m_02, m_12, m_22}} {}

            // Constructor a partir de tres vectores columna
            Matrix3D(   linear::math::Vector3D& a,
                        linear::math::Vector3D& b,
                        linear::math::Vector3D& c
            ):          arr_2D{ {a.x, a.y, a.z},
                                {b.x, b.y, b.z},
                                {c.x, c.y, c.z}} {}

            // Acceso por (fila, columna)
            inline float& operator()(int i, int j) {
                assert(0 <= i && i <= 2);
                assert(0 <= j && j <= 2);
                return arr_2D[j][i];
            }

            // Versión constante del acceso por (fila, columna)
            inline const float& operator()(int i, int j) const {
                assert(0 <= i && i <= 2);
                assert(0 <= j && j <= 2);
                return arr_2D[j][i];
            }

            // Devuelve la columna j como Vector3D
            inline Vector3D& operator[](int j) {
                assert(j >= 0 && j <= 2);
                return *reinterpret_cast<Vector3D*>(arr_2D[j]);
            }

            // Versión constante del acceso por columna
            inline const Vector3D& operator[](int j) const {
                assert(j >= 0 && j <= 2);
                return *reinterpret_cast<const Vector3D*>(arr_2D[j]);
            }

            // Multiplicación y división de todos los elementos por un escalar
            inline void operator*=(float s) {
                for (size_t i = 0; i <= 2; i++)
                    for (size_t j = 0; j <= 2; j++)
                        arr_2D[j][i] *= s;
            }

            inline void operator/=(float s) {
                for (size_t i = 0; i <= 2; i++)
                    for (size_t j = 0; j <= 2; j++)
                        arr_2D[j][i] /= s;
            }

            // Imprime la matriz en formato legible por filas
            inline friend std::ostream& operator<<(std::ostream& os, const Matrix3D& v) {
                os  << "["  << "  " << v(0,0) << ", " << v(1,0) << ", " << v(2,0) << '\n'
                            << "   " << v(0,1) << ", " << v(1,1) << ", " << v(2,1) << '\n'
                            << "   " << v(0,2) << ", " << v(1,2) << ", " << v(2,2) << "  ]";
                return os;
            }
    };

    // Suma de dos matrices elemento a elemento
    inline Matrix3D operator+(const Matrix3D& a, const Matrix3D& b) {
        return Matrix3D{    a(0,0)+b(0,0), a(0,1)+b(0,1), a(0,2)+b(0,2),
                            a(1,0)+b(1,0), a(1,1)+b(1,1), a(1,2)+b(1,2),
                            a(2,0)+b(2,0), a(2,1)+b(2,1), a(2,2)+b(2,2) };
    }

    // Resta de dos matrices elemento a elemento
    inline Matrix3D operator-(const Matrix3D& a, const Matrix3D& b) {
        return Matrix3D{    a(0,0)-b(0,0), a(0,1)-b(0,1), a(0,2)-b(0,2),
                            a(1,0)-b(1,0), a(1,1)-b(1,1), a(1,2)-b(1,2),
                            a(2,0)-b(2,0), a(2,1)-b(2,1), a(2,2)-b(2,2) };
    }

    // Multiplicación de dos matrices (producto estándar fila por columna)
    inline Matrix3D operator*(const Matrix3D& a, const Matrix3D& b) {
        return Matrix3D{
            a(0,0)*b(0,0)+a(0,1)*b(1,0)+a(0,2)*b(2,0),
            a(0,0)*b(0,1)+a(0,1)*b(1,1)+a(0,2)*b(2,1),
            a(0,0)*b(0,2)+a(0,1)*b(1,2)+a(0,2)*b(2,2),

            a(1,0)*b(0,0)+a(1,1)*b(1,0)+a(1,2)*b(2,0),
            a(1,0)*b(0,1)+a(1,1)*b(1,1)+a(1,2)*b(2,1),
            a(1,0)*b(0,2)+a(1,1)*b(1,2)+a(1,2)*b(2,2),

            a(2,0)*b(0,0)+a(2,1)*b(1,0)+a(2,2)*b(2,0),
            a(2,0)*b(0,1)+a(2,1)*b(1,1)+a(2,2)*b(2,1),
            a(2,0)*b(0,2)+a(2,1)*b(1,2)+a(2,2)*b(2,2) };
    }

    // Multiplicación de matriz por vector (transforma el vector)
    inline Vector3D operator*(const Matrix3D& m, const Vector3D& v) {
        return Vector3D{    m(0,0)*v.x + m(1,0)*v.y + m(2,0)*v.z,
                            m(0,1)*v.x + m(1,1)*v.y + m(2,1)*v.z,
                            m(0,2)*v.x + m(1,2)*v.y + m(2,2)*v.z };
    }

    // intercambia filas por columnas
    inline Matrix3D Transpose(const Matrix3D& a) {
        Matrix3D temp{};
        for (size_t i = 0; i <= 2; i++)
            for (size_t j = 0; j <= 2; j++)
                temp(i,j) = a(j,i);
        return temp;
    }
}

#endif