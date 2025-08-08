#pragma once
#include <string>
#include "Scene.h"

struct RenderConfig {
    int         resolutionWidth;
    int         resolutionHeight;
    int         samplesPerPixel;
    int         maxDepth;
    Scene       scene;
};
