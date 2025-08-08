#pragma once
#include "Scene.h"
#include "Camera.h"
#include <string>

class Raytracer {
public:
    static bool traceRay(
        const Scene& scene, 
        const Ray& ray, 
        int depth, 
        glm::vec3& hitColor
    );

private:
    static bool traceShadow(
        const Scene& scene,
        const Ray& ray,
        float maxDistance
    );
};