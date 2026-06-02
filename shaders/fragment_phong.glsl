#version 410 core

in vec2 tc;
in vec3 normal;
in vec3 FragPos;

uniform sampler2D textureDiffuse;

uniform vec3 lightPos;
uniform vec3 viewPos;

uniform vec3 lightAmbient;
uniform vec3 lightDiffuse;
uniform vec3 lightSpecular;

uniform vec3  matAmbient;
uniform vec3  matSpecular;
uniform float matShininess;

// Color sólido de fallback (cuando el modelo no tiene textura)
uniform vec3  solidColor;
// 1.0 = usar textura, 0.0 = usar solidColor
uniform float useTexture;

out vec4 FragColor;

void main()
{
    // Elegimos el color base: textura o color sólido
    vec3 objectColor = mix(solidColor, texture(textureDiffuse, tc).rgb, useTexture);

    // Ambiente
    vec3 ambient = lightAmbient * matAmbient * objectColor;

    // Difusa
    vec3 norm     = normalize(normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3 diffuse  = lightDiffuse * diff * objectColor;

    // Especular (Phong)
    vec3 viewDir    = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), matShininess);
    vec3 specular   = lightSpecular * spec * matSpecular;

    FragColor = vec4(ambient + diffuse + specular, 1.0);
}