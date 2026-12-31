#ifndef RAY_H
#define RAY_H
#include <glm/vec3.hpp>

namespace eng {
struct Ray {
  glm::vec3 origin;
  glm::vec3 direction;

  glm::vec3 At(float t) const { return origin + direction * t; }
};
} // namespace eng
#endif
