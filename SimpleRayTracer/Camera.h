#pragma once
#include <glm/glm.hpp>
#include "Ray.h"

class Camera {
public:
	glm::vec3 position;
	glm::vec3 forward;
	glm::vec3 right;
	glm::vec3 up;
	
	float fovRad;
	float aspectRatio;

	Camera(const glm::vec3& position, const glm::vec3& forward, const glm::vec3& up, float fov, float aspectRatio)
		: position(position), 
		  forward(glm::normalize(forward)), 
		  up(glm::normalize(up)),
		  aspectRatio(aspectRatio)
	{
		right = glm::normalize(glm::cross(forward, up));
		fovRad = glm::radians(fov);
	}

    Ray getRay(float u, float v) const {
        float viewportHeight = 2.0f * tan(fovRad / 2.0f);
        float viewportWidth = viewportHeight * aspectRatio;

        glm::vec3 horizontal = right * viewportWidth;
        glm::vec3 vertical = up * viewportHeight;

        glm::vec3 rayDirection = glm::normalize(forward + u * horizontal + v * vertical);

        return Ray(position, rayDirection);
    }
};