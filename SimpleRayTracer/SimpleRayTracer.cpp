// SimpleRayTracer.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Renderer.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"
#include "Plane.h"
#include "RenderConfig.h"
#include "ConfigLoader.h"
#include <glm/glm.hpp>
#include <random>
#include <nlohmann/json.hpp>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        throw std::runtime_error("Invalid arguments");
    }

    std::string configFile = argv[1];
	std::string renderPath = argv[2];

    RenderConfig renderConfig = ConfigLoader::loadConfig(configFile);

    Renderer::render(
        renderConfig.scene,
        renderConfig.resolutionWidth,
        renderConfig.resolutionHeight,
        renderConfig.samplesPerPixel,
        renderConfig.maxDepth,
        renderPath
    );
    return 0;
}