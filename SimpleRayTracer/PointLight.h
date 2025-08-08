#pragma once
#include <glm/glm.hpp>

class PointLight {
public:
	glm::vec3 position;
	glm::vec3 color;

	PointLight(const glm::vec3& position, const glm::vec3& color)
		: position(position), color(color)
	{
	}
};