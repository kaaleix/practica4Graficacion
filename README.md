# Proyecto 1

**Graficación por Computadora | Semestre 2026-II**

Facultad de Ciencias, UNAM

Karla Alejandra Camacho Gutiérrez

---

## Descripción

Visualizador de modelos tridimensionales en formato OBJ desarrollado en C++ con OpenGL, GLEW y GLFW. Permite visualizar múltiples modelos en tres modos de dibujo distintos y aplicar transformaciones interactivas mediante teclado y mouse.

---

## Requisitos

- CMake 3.24 o superior
- Compilador C++20 (clang o gcc)
- OpenGL
- GLEW
- GLFW3
- GLM

En macOS con Homebrew:

```bash
brew install glfw glew glm
```

---

## Compilación

```bash
git clone https://github.com/kaaleix/proyecto1Graficacion.git
cd proyecto1
cmake -B build
cmake --build build 
```

---

## Ejecución

```bash
./build/proyecto1 
```

---

## Uso

### Selección de modelo

| Tecla | Modelo |
|-------|--------|
| `1` | Teapot |
| `2` | Bunny |
| `3` | Base |
| `4` | Dragon |
| `5` | Happy Buddha |

> Al cambiar de modelo se imprime en terminal el número de vértices y caras.

### Modos de visualización

| Tecla | Modo |
|-------|------|
| `T` | Superficie — triángulos con color distinto por cara |
| `A` | Wireframe — aristas del modelo |
| `P` | Nube de puntos — solo vértices |

### Transformaciones del modelo

| Tecla | Acción |
|-------|--------|
| `X` | Rotar en eje X |
| `Y` | Rotar en eje Y |
| `Z` | Rotar en eje Z |
| `E` | Escalar hacia arriba |
| `W` | Escalar hacia abajo |
| `→` | Trasladar a la derecha |
| `←` | Trasladar a la izquierda |
| `↑` | Trasladar hacia adelante |
| `↓` | Trasladar hacia atrás |

### Control de cámara

| Acción | Control |
|--------|---------|
| Rotar cámara | Click izquierdo + arrastrar |
| Mover en X | `R` (derecha) / `L` (izquierda) |
| Mover en Y | `U` (arriba) / `D` (abajo) |
| Mover en Z | `F` (adelante) / `B` (atrás) |
| Resetear cámara | `ENTER` |
| Salir | `ESC` |

---
## Implementación matemática

Las clases `Vector3D`, `Matrix3D` y `Matrix4D` son implementaciones dentro del namespace `linear::math`, sin uso de GLM en el proyecto. Incluyen:

- Operaciones vectoriales: suma, resta, producto punto, producto cruz, normalización, distancia
- Transformaciones: traslación, escalamiento, rotación por eje arbitrario
- Proyección en perspectiva
- Cámara orbital
- Bounding box automática para centrar cualquier modelo en la escena

## Imágenes

### Modo Superficie
![Superficie](imagenes/teapotT.png)

### Modo Wireframe
![Wireframe](imagenes/bunnyA.png)

### Modo Nube de Puntos
![Puntos](imagenes/carN.png)