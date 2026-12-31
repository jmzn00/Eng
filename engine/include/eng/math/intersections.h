#ifndef INTERSECTIONS_H
#define INTERSECTIONS_H
#include "eng/math/bounds.h"
#include "eng/math/ray.h"
#include <glm.hpp>
#include <optional>

namespace eng {
inline std::optional<float> IntersectRayBounds(const Ray &ray,
                                               const Bounds &bounds) {
  const glm::vec3 min = bounds.center - bounds.extents;
  const glm::vec3 max = bounds.center + bounds.extents;

  float tMin = 0.0f;
  float tMax = std::numeric_limits<float>::infinity();

  for (int i = 0; i < 3; ++i) {
    const float origin = ray.origin[i];
    const float direction = ray.direction[i];

    if (std::abs(direction) < 1e-8f) {
      if (origin < min[i] || origin > max[i]) {
        return std::nullopt;
      }
      continue;
    }

    float t1 = (min[i] - origin) / direction;
    float t2 = (max[i] - origin) / direction;

    if (t1 > t2) {
      std::swap(t1, t2);
    }
    tMin = std::max(tMin, t1);
    tMax = std::min(tMax, t2);

    if (tMin > tMax) {
      return std::nullopt;
    }
  }
  return tMin;
}
} // namespace eng
#endif
