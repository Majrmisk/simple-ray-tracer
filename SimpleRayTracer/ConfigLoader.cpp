#include "ConfigLoader.h"
#include "RenderConfig.h"
#include "Camera.h"
#include "Scene.h"
#include "Plane.h"
#include "Sphere.h"
#include "Material.h"
#include "PointLight.h"

#include <fstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

static glm::vec3 toVec3(const json& a) {
    return { a.at(0).get<float>(),
             a.at(1).get<float>(),
             a.at(2).get<float>() };
}

static Camera parseCamera(const json& camera, int width, int height) {
    float aspect = float(width) / float(height);
    return Camera(
        toVec3(camera["position"]),
        toVec3(camera["forward"]),
        toVec3(camera["up"]),
        camera["fov"].get<float>(),
        aspect
    );
}

static void parseObjects(const json& objects, Scene& scene) {
    for (auto& object : objects) {
        auto materialJson = object["material"];
        Material material(
            toVec3(materialJson["color"]),
            materialJson.value("reflectivity", 0.0f),
            materialJson.value("specular", 0.5f),
            materialJson.value("shininess", 32.0f)
        );

        std::string type = object["type"].get<std::string>();

        if (type == "plane") {
            scene.addObject(new Plane(
                toVec3(object["point"]),
                toVec3(object["normal"]),
                material
            ));
        }
        else if (type == "sphere") {
            scene.addObject(new Sphere(
                toVec3(object["center"]),
                object["radius"].get<float>(),
                material
            ));
        }
        else {
            throw std::runtime_error("Unknown object type: " + type);
        }
    }
}

static void parseLights(const json& lights, Scene& scene) {
    for (auto& light : lights) {
        std::string type = light["type"].get<std::string>();
        if (type == "point") {
            scene.addLight(PointLight(
                toVec3(light["position"]),
                toVec3(light["color"])
            ));
        }
        else {
            throw std::runtime_error("Unknown light type: " + type);
        }
    }
}

RenderConfig ConfigLoader::loadConfig(const std::string& jsonPath) {
    std::ifstream stream(jsonPath);
    if (!stream) {
        throw std::runtime_error("Failed to open " + jsonPath);
    }

    json json;
    stream >> json;

    int width = json["resolution"]["width"];
    int height = json["resolution"]["height"];
    int samplesPerPixel = json["samplesPerPixel"];
    int maxDepth = json["maxRecursionDepth"];
    float aspectRatio = float(width) / height;

    Scene scene = Scene(parseCamera(json["camera"], width, height));
    parseObjects(json["objects"], scene);
	parseLights(json["lights"], scene);

	return RenderConfig{
		width,
		height,
		samplesPerPixel,
		maxDepth,
		scene
	};
}
