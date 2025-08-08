#pragma once
#include <string>
#include "RenderConfig.h"

class ConfigLoader {
public:
    static RenderConfig loadConfig(const std::string& jsonPath);
};
