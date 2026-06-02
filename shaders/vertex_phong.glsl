#version 410 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texCoord;
layout (location = 2) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 tc;
out vec3 normal;
out vec3 FragPos;

void main()
{
    // Posición final en clip space
    gl_Position = projection * view * model * vec4(position, 1.0);

    // Coordenadas de textura pasan sin cambio
    tc = texCoord;

    // Posición del fragmento en espacio mundo (para calcular dirección a la luz)
    FragPos = vec3(model * vec4(position, 1.0));

    // Las normales se transforman con la matriz normal, no con model directamente
    normal = mat3(transpose(inverse(model))) * aNormal;
}