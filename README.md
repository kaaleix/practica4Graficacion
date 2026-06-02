# Práctica 4

**Graficación por Computadora**

Karla Alejandra Camacho Gutiérrez

---

## Descripción

Escena 3D interactiva desarrollada en C++ con OpenGL, GLEW y GLFW. Muestra cuatro modelos OBJ dentro de una habitación explorable texturizada. Incluye carga de texturas con SOIL2, iluminación Phong (ambiente + difusa + especular) y cámara en primera persona con restricción de movimiento.

---

## Compilación

```bash
cmake -B build
cmake --build build
```

---

## Ejecución

```bash
./build/proyecto1
```

---

## Controles

| Tecla / Acción | Resultado |
|----------------|-----------|
| `W` | Avanzar |
| `S` | Retroceder |
| `A` | Desplazarse a la izquierda |
| `D` | Desplazarse a la derecha |
| Mouse | Rotar la dirección de vista |
| `ESC` | Salir |

---

## Implementación

### Habitación explorable (punto extra)

La clase `Room` implementa un cubo grande renderizado desde adentro.

| Cara | Textura |
|------|---------|
| Piso | Mosaico |
| Techo | Mármol |
| Paredes norte/sur | Madera |
| Paredes este/oeste | Metal |

### Modelos y texturas

Cuatro modelos OBJ distintos posicionados en el piso de la habitación, cada uno con textura diffuse cargada con SOIL2:

| Modelo | Textura |
|--------|---------|
| Crash Bandicoot | Madera |
| Cisne | Mármol |
| Carro | Metal |
| Foca | Mosaico |

### Iluminación — modelo de Phong

Implementada en `vertex_phong.glsl` y `fragment_phong.glsl`. Una luz puntual en el centro de la habitación con componentes ambiente, difusa y especular.

### Cámara FPS

Implementada en `FPSCamera`. Almacena vectores `front`, `right` y `up` calculados desde ángulos yaw/pitch. La vista se reconstruye cada frame con `lookAt(position, position + front, up)`.

### Math library

Clases `Vector3D`, `Matrix3D` y `Matrix4D` propias en el namespace `linear::math`

---

### Escena final de la practica
![escena](escenaP4.png)