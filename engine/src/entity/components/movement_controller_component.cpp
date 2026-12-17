#include "eng/entity/components/movement_controller/movement_controller_component.h"
#include "eng/entity/entity.h"
#include "eng/input/input.h"
#include "eng/physics/physics_simulation.h"

#include <detail/func_geometric.hpp>
#include <glm.hpp>
namespace eng {
void MovementControllerComponent::FixedTick(const FixedTickContent &tick) {
  glm::vec2 direction{0.0f};

  if (tick.input.IsKeyPressed(GLFW_KEY_W))
    direction.y -= 1.0f;
  if (tick.input.IsKeyPressed(GLFW_KEY_S))
    direction.y += 1.0f;
  if (tick.input.IsKeyPressed(GLFW_KEY_A))
    direction.x -= 1.0f;
  if (tick.input.IsKeyPressed(GLFW_KEY_D))
    direction.x += 1.0f;

  if (glm::dot(direction, direction) > 1.0f) {
    direction = glm::normalize(direction);
  }

  glm::vec3 velocity{direction.x, 0.0f, direction.y};
  tick.physics.SetEntityLinearVelocity(tick.owner.GetID(),
                                       velocity * m_moveSpeed);
}
void MovementControllerComponent::Tick(const TickContent &tick) {}
} // namespace eng
