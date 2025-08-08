#pragma once
#include <vector>
#include "Sphere.h"
#include "PointLight.h"
#include "Plane.h"
#include "Camera.h"

class Scene {
public:
	std::vector<Object*> objects;
	std::vector<PointLight> lights;
	Camera camera;

	Scene(const Camera& camera) : camera(camera) {}

	void addObject(Object* object) {
		objects.push_back(object);
	}

	void addLight(const PointLight& light) {
		lights.push_back(light);
	}
};
