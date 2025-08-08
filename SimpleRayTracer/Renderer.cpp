#include "Renderer.h"
#include <fstream>
#include <random>
#include "Raytracer.h"
#include "Scene.h"
#include "Ray.h"

static float randomFloat() {
	static std::uniform_real_distribution<float> dist(0.0f, 1.0f);
	static std::default_random_engine engine;
	return dist(engine);
}

void Renderer::render(
		const Scene& scene,
		int imgWidth,
		int imgHeight,
		int samplesPerPixel,
		int maxDepth,
		const std::string& outputFile) {

	std::ofstream file(outputFile);
	file << "P3\n" << imgWidth << " " << imgHeight << "\n255\n";

	for (int y = 0; y < imgHeight; y++) {
		for (int x = 0; x < imgWidth; x++) {
			glm::vec3 color(0.0f);

			for (int s = 0; s < samplesPerPixel; s++) {
				// anti-aliasing
				float u = (2.0f * (x + randomFloat()) / imgWidth) - 1.0f;
				float v = (2.0f * (y + randomFloat()) / imgHeight) - 1.0f;

				Ray ray = scene.camera.getRay(u, v);
				glm::vec3 sampleColor(0.0f);
				Raytracer::traceRay(scene, ray, maxDepth, sampleColor);
				color += sampleColor;
			}

			color /= static_cast<float>(samplesPerPixel);

			file << static_cast<int>(255 * color.r) << " "
				 << static_cast<int>(255 * color.g) << " "
				 << static_cast<int>(255 * color.b) << "\n";
		}
	}

	file.close();
};
