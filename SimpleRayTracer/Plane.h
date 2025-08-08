#pragma once
#include <glm/glm.hpp>
#include "Ray.h"
#include "Object.h"

class Plane : public Object {
public:
	glm::vec3 normal;
	glm::vec3 point;

	Plane(const glm::vec3& point, const glm::vec3& normal, const Material& material)
		: Object(material), point(point), normal(glm::normalize(normal))
	{
	}

	bool intersect(const Ray& ray, float& t) const override
	{
		const float denom = glm::dot(normal, ray.direction);
		if (std::fabs(denom) < 1e-6f) {
			return false;
		}

		const glm::vec3 p0l0 = point - ray.origin;
		t = glm::dot(p0l0, normal) / denom;
		return t > 1e-4f;
	}

	glm::vec3 getNormal(const glm::vec3& /*point*/) const override {
		return normal;
	}
};