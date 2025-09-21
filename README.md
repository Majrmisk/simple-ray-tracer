# SimpleRayTracer

A simple CPU ray‐tracer written in C++.

---

## Features

- **Basic geometry**: spheres and planes  
- **Anti-aliasing**
- **Configurable materials**: diffuse color, specular highlights, shininess, reflectivity  
- **JSON scenes**: load camera, objects, lights, and render settings from a file  
- **PPM output**

---

## Example Render

![Render 1](renders/render1.png) 

---

## Libraries Used

- GLM - math
- nlohmann/json - JSON parsing

---

## Example Scene File

```json
{
  "resolution": { "width": 800, "height": 600 },
  "samplesPerPixel": 16,
  "maxRecursionDepth": 10,
  "camera": {
    "position": [ -2.0, 0.0, 0.0 ],
    "forward": [ 1.0, 0.0, 0.0 ],
    "up": [ 0.0, 0.0, 1.0 ],
    "fov": 30.0
  },
  "objects": [
    {
      "type": "plane",
      "point": [ 0.0, 0.0, 1.0 ],
      "normal": [ 0.0, 0.0, -1.0 ],
      "material": {
        "color": [ 1.0, 1.0, 1.0 ],
        "reflectivity": 0.03
      }
    },
    {
      "type": "sphere",
      "center": [ 4.0, 2.0, 0.0 ],
      "radius": 1.0,
      "material": {
        "color": [ 0.5, 0.5, 0.9 ],
        "reflectivity": 0.0,
        "specular": 0.2,
        "shininess": 16.0
      }
    }
  ],
  "lights": [
    {
      "type": "point",
      "position": [ 1.0, -5.0, 0.0 ],
      "color":    [ 2.5, 2.5, 2.5 ]
    }
  ]
}
```

---

## License
This project is licensed under the [Apache License 2.0](./LICENSE).
