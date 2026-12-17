#ifndef MOVEMENT_CONTROLLER_COMPONENT_H
#define MOVEMENT_CONTROLLER_COMPONENT_H

#include "eng/entity/components/tickable_component.h"
namespace eng {
class MovementControllerComponent final : public TickableComponent {
public:
  explicit MovementControllerComponent(float moveSpeed = 5.0f)
      : m_moveSpeed{moveSpeed} {}
  void FixedTick(const FixedTickContent &tick) override;
  void Tick(const TickContent &tick) override;

private:
  float m_moveSpeed;
};
} // namespace eng

#endif
