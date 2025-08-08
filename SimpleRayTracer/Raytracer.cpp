#include "Raytracer.h"
#include <fstream>
#include <random>

bool Raytracer::traceRay(
		const Scene& scene, 
		const Ray& ray, 
		int depth, 
		glm::vec3& hitColor) {

	hitColor = glm::vec3(0.05f);
	if (depth <= 0) {
		return false;
	}

	Material hitMaterial(glm::vec3(1.0f));
	float closestHit = std::numeric_limits<float>::max();
	bool hit = false;
	glm::vec3 hitPoint, normal;


	float t;
	for (const auto& object : scene.objects) {
		if (object->intersect(ray, t) && t < closestHit) {
			hit = true;
			closestHit = t;

			hitPoint = ray.origin + t * ray.direction;
			normal = object->getNormal(hitPoint);
			hitMaterial = object->material;
		}
	}

	if (!hit) {
		return false;
	}

	for (const auto& light : scene.lights) {

		glm::vec3 lightDir = glm::normalize(light.position - hitPoint);
		glm::vec3 viewDir = glm::normalize(ray.origin - hitPoint);
		glm::vec3 halfwayDir = glm::normalize(lightDir + viewDir);

		float distance = glm::length(light.position - hitPoint);
		float attenuation = 1.0f / (1.0f + 0.2f * distance + 0.002f * distance * distance);

		float diffuse = glm::max(glm::dot(normal, lightDir), 0.0f);
		float specular = pow(glm::max(glm::dot(normal, halfwayDir), 0.0f), hitMaterial.shininess);

		Ray shadowRay(hitPoint + 0.01f * normal, lightDir);

		if (!traceShadow(scene, shadowRay, distance)) {
			hitColor += (diffuse * hitMaterial.color + specular * hitMaterial.specular) * light.color * attenuation;
			hitColor = glm::clamp(hitColor, 0.0f, 1.0f);
		}
	}

	if (hitMaterial.reflectivity <= 0.0f) {
		return true;
	}

	glm::vec3 reflectionDir = glm::reflect(ray.direction, normal);
	Ray reflectionRay(hitPoint + 0.01f * normal, reflectionDir);

	glm::vec3 reflectionColor;
	if (traceRay(scene, reflectionRay, depth - 1, reflectionColor)) {
		hitColor += hitMaterial.reflectivity * reflectionColor;
		hitColor = glm::clamp(hitColor, 0.0f, 1.0f);
	}

	return true;
}

bool Raytracer::traceShadow(const Scene& scene, const Ray& ray, float maxDistance) {
	for (const auto& object : scene.objects) {
		float t;
		if (object->intersect(ray, t) && t > 0.01f && t < maxDistance) {
			return true;
		}
	}
	return false;
}
