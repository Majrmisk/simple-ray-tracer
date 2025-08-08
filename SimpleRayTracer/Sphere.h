#pragma once
#include <glm/glm.hpp>
#include "Ray.h"
#include "Object.h"

class Sphere : public Object {
public:
	glm::vec3 center;
	float radius;

	Sphere(const glm::vec3& center, float radius, const Material& material)
		: Object(material), center(center), radius(radius)
	{
	}

	bool intersect(const Ray& ray, float& t) const override {
		glm::vec3 oc = ray.origin - center;

		float a = glm::dot(ray.direction, ray.direction);
		float b = 2.0f * glm::dot(oc, ray.direction);
		float c = glm::dot(oc, oc) - radius * radius;

		float discriminant = b * b - 4 * a * c;
		if (discriminant < 0) {
			return false;
		}

		float t0 = (-b - sqrt(discriminant)) / (2.0f * a);
		float t1 = (-b + sqrt(discriminant)) / (2.0f * a);

		if (t0 > 0) {
			t = t0;
		}
		else if (t1 > 0) {
			t = t1;
		}
		else {
			return false;
		}
		return true;
	}

	glm::vec3 getNormal(const glm::vec3& point) const override {
		return glm::normalize(point - center);
	}
};