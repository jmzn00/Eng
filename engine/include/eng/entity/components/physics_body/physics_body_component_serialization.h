#ifndef PHYSICS_BODY_COMPONENT_SERIALIZATION_H
#define PHYSICS_BODY_COMPONENT_SERIALIZATION_H
#include "eng/entity/components/physics_body/physics_body_component.h"
#include "eng/entity/components/serialization_util.h"
#include <nlohmann/json.hpp>
#include <stdexcept>
namespace eng {
inline nlohmann::json EncodePhysics(const PhysicsBodyComponent &physics) {
  return {{"type", static_cast<int>(physics.type)},
          {"extents", util::WriteVec3(physics.boxHalfExtents)},
          {"density", physics.density},
          {"friction", physics.friction}};
}
inline PhysicsBodyComponent DecodePhysics(const nlohmann::json block) {
  const auto &type = block.at("type");
  if (!type.is_number_integer() || (type < 0 || type > 1)) {
    throw std::runtime_error("PHYSICS_TYPE IS INVALID");
  }

  PhysicsBodyComponent component;
  component.type = type;
  component.boxHalfExtents = util::ReadVec3(block.at("extents"));
  component.density = block.at("density").get<float>();
  component.friction = block.at("friction").get<float>();

  return component;
}
} // namespace eng
#endif
