#pragma once
#include <glm/glm.hpp>
#include "Ray.h"
#include "Material.h"

class Object {
public:
    Material material;

    Object(const Material& material) : material(material) {}

    virtual ~Object() = default;

    virtual bool intersect(const Ray& ray, float& t) const = 0;

    virtual glm::vec3 getNormal(const glm::vec3& point) const = 0;
};