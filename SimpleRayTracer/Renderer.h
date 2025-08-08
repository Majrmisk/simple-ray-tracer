#pragma once
#include "Scene.h"
#include "Camera.h"
#include <string>

class Renderer {
public:
    static void render(
        const Scene& scene, 
        int imgWidth, 
        int imgHeight,
        int samplesPerPixel,
        int maxDepth,
        const std::string& outputFile
    );
};