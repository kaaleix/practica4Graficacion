#ifndef VECTOR3D_H
#define VECTOR3D_H
#include <iostream>
#include <cmath>
#include <cassert>

// Namespace para organizar las clases matemáticas del proyecto
namespace linear::math {

    // Representa un vector de 3 componentes flotantes (x, y, z)
    struct Vector3D {
        float x{}, y{}, z{};

        // Constructor por default, inicializa en cero
        Vector3D() = default;

        // Constructor con valores iniciales
        Vector3D(float a, float b, float c) : x{a}, y{b}, z{c} {}

        Vector3D(const Vector3D& other) = default;

        // Devuelve puntero al primer elemento, necesario para enviar datos a OpenGL
        const float* data() const { return &x; }

        // Acceso por índice: 0=x, 1=y, 2=z
        inline float& operator[](int i) {
            assert(0 <= i && i <= 2);
            return *(&x + i);
        }

        // Versión constante del acceso por índice
        inline const float& operator[](int i) const {
            assert(0 <= i && i <= 2);
            return *(&x + i);
        }

        // Asignación de un vector a otro, evita auto asignación
        inline Vector3D& operator=(const Vector3D& other) {
            if (this != &other) { x = other.x; y = other.y; z = other.z; }
            return *this;
        }

        // Suma, resta, multiplicación y división por escalar en lugar
        inline void operator+=(float s) { x+=s; y+=s; z+=s; }
        inline void operator-=(float s) { x-=s; y-=s; z-=s; }
        inline void operator*=(float s) { x*=s; y*=s; z*=s; }
        inline void operator/=(float s) { x/=s; y/=s; z/=s; }

        // Imprime el vector en formato columna
        inline friend std::ostream& operator<<(std::ostream& os, const Vector3D& v) {
            os << "[ " << v.x << "\n  " << v.y << "\n  " << v.z << " ]";
            return os;
        }
    };

    // Multiplicación y división de vector por escalar
    inline Vector3D operator*(const Vector3D& v, float s) { return {v.x*s, v.y*s, v.z*s}; }
    inline Vector3D operator/(const Vector3D& v, float s) { return {v.x/s, v.y/s, v.z/s}; }

    // Suma y resta entre dos vectores componente a componente
    inline Vector3D operator+(const Vector3D& v, const Vector3D& u) { return {v.x+u.x, v.y+u.y, v.z+u.z}; }
    inline Vector3D operator-(const Vector3D& v, const Vector3D& u) { return {v.x-u.x, v.y-u.y, v.z-u.z}; }

    // Longitud del vector: raíz cuadrada de la suma de cuadrados
    inline float Magnitude(const Vector3D& v) { return std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z); }

    // Devuelve el vector con longitud 1 manteniendo su dirección
    inline Vector3D Normalize(const Vector3D& v) {
        float mag = Magnitude(v);
        if (mag == 0) return Vector3D{};
        return v / mag;
    }

    // Producto punto para medir cuánto apuntan en la misma dirección dos vectores
    inline float Dot(const Vector3D& v, const Vector3D& u) { return v.x*u.x + v.y*u.y + v.z*u.z; }

    // Producto cruz
    // devuelve un vector perpendicular a los dos dados
    inline Vector3D Cross(const Vector3D& v, const Vector3D& u) {
        return { v.y*u.z - v.z*u.y, v.z*u.x - v.x*u.z, v.x*u.y - v.y*u.x };
    }

    // Distancia euclidiana entre dos puntos en el espacio
    inline float Distance(const Vector3D& a, const Vector3D& b) { return Magnitude(a - b); }
}

#endif