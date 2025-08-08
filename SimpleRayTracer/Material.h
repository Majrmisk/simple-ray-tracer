#pragma once
#include <glm/glm.hpp>

class Material {
public:
    glm::vec3 color;
    float reflectivity;
    float specular;
    float shininess;

    Material(const glm::vec3& color = glm::vec3(1.0f),
        float reflectivity = 0.0f,
        float specular = 0.5f,
        float shininess = 32.0f) : 
            color(color),
            reflectivity(reflectivity),
            specular(specular),
            shininess(shininess) {
    }
};