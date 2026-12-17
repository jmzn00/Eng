#ifndef TICKABLE_COMPONENT_H
#define TICKABLE_COMPONENT_H

namespace eng {
class Entity;
class Input;
class PhysicsSimulation;

struct FixedTickContent {
  Entity &owner;
  Input &input;
  PhysicsSimulation &physics;
  float dt;
};
struct TickContent {
  float dt;
};

class TickableComponent {
public:
  virtual ~TickableComponent() = default;

  virtual void FixedTick(const FixedTickContent &tick) = 0;
  virtual void Tick(const TickContent &tick) = 0;
};
} // namespace eng
#endif
