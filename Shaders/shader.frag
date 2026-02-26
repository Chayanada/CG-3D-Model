#version 330 core

in vec4 vCol;
in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;
out vec4 colour;

uniform vec3 lightColour;
uniform vec3 lightPos;

uniform sampler2D texture2D;
uniform vec3 viewPos;

vec3 ambientLight()
{
    float ambientStrength = 0.5f;
    vec3 ambient = lightColour * ambientStrength;

    return ambient;
}

vec3 diffuseLight()
{
    float diffuseStrength = 0.5f;
    //difuse light = normal dot light direction
    vec3 norm = normalize(Normal);
    //light direction = light position - fragment position
    //frag position = position of the vertex in world space
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0f);
    vec3 diffuse = diffuseStrength * diff * lightColour;
    return diffuse;
}

vec3 specularLight()
{
    float specularStrength = 0.8;
    float shininess = 64.0;
    //specular light = view direction dot reflect direction
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 norm = normalize(Normal);
    vec3 reflectDir = reflect(-lightDir, norm);
    vec3 viewDir = normalize(viewPos - FragPos);

    //Phong specular
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0f), shininess);

    //Blinn-Phong specular
    vec3 halfwayDir = normalize((lightDir + viewDir) / 2.0);
    float spec = pow(max(dot(norm, halfwayDir), 0.0f), shininess);

    vec3 specular = lightColour * spec * specularStrength;
    return specular;
}

void main()
{   
    //colour = texture(texture2D, TexCoord) * vec4(specularLight(), 1.0);

    //colour = texture(texture2D, TexCoord) * vec4(ambientLight() + diffuseLight(), 1.0f);
    //Phong Shading = ambient + diffuse + specular
    colour = texture(texture2D, TexCoord) * vec4(ambientLight() + diffuseLight() + specularLight(), 1.0);
}